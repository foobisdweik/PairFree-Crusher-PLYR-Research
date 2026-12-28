import SwiftUI

/// An editable band supplied by a verified control binding.
struct EQBand: Identifiable, Equatable {
    let id: String
    let frequencyHz: Double
    let gainRange: ClosedRange<Double>
    let gainStep: Double
    private(set) var gainDB: Double

    init?(id: String, frequencyHz: Double, gainRange: ClosedRange<Double>,
          gainStep: Double, gainDB: Double) {
        let span = gainRange.upperBound - gainRange.lowerBound
        guard !id.isEmpty, frequencyHz.isFinite, frequencyHz > 0, span.isFinite, span > 0,
              gainStep.isFinite, gainStep > 0, gainStep <= span,
              gainDB.isFinite, gainRange.contains(gainDB) else { return nil }
        self.id = id
        self.frequencyHz = frequencyHz
        self.gainRange = gainRange
        self.gainStep = gainStep
        self.gainDB = gainDB
    }

    mutating func updateGain(_ proposed: Double) {
        guard proposed.isFinite else { return }
        let lower = gainRange.lowerBound
        let upper = gainRange.upperBound
        let bounded = min(upper, max(lower, proposed))
        let steps = ((bounded - lower) / gainStep).rounded()
        let stepped = lower + steps * gainStep
        gainDB = min(upper, max(lower, stepped))
    }

    var frequencyLabel: String {
        if frequencyHz >= 1_000 {
            return "\((frequencyHz / 1_000).formatted(.number.precision(.fractionLength(0...3)))) kHz"
        }
        return "\(frequencyHz.formatted(.number.precision(.fractionLength(0...3)))) Hz"
    }
}

/// Drag handles and keyboard controls stage the same values in the caller's binding.
struct EQCurveEditor: View {
    @Binding var bands: [EQBand]
    var isEditable = true

    private static let plotSpace = "EQ curve plot"

    var body: some View {
        if bands.isEmpty || Set(bands.map(\.id)).count != bands.count {
            Label("No calibrated EQ bands", systemImage: "chart.xyaxis.line")
                .foregroundStyle(.secondary)
        } else {
            let ordered = bands.sorted { $0.frequencyHz < $1.frequencyHz }
            VStack(alignment: .leading, spacing: 12) {
                chart(ordered)
                    .frame(height: 150)
                    .accessibilityHidden(true)
                ForEach(ordered) { band in
                    bandControls(band)
                }
            }
            .disabled(!isEditable)
        }
    }

    private func chart(_ bands: [EQBand]) -> some View {
        GeometryReader { geometry in
            let plot = EQPlot(bands: bands, size: geometry.size)
            ZStack {
                RoundedRectangle(cornerRadius: 8)
                    .fill(.quaternary.opacity(0.25))
                if plot.gainRange.contains(0) {
                    Path { line in
                        let y = plot.y(for: 0)
                        line.move(to: CGPoint(x: plot.frame.minX, y: y))
                        line.addLine(to: CGPoint(x: plot.frame.maxX, y: y))
                    }
                    .stroke(.secondary.opacity(0.5), style: StrokeStyle(lineWidth: 1, dash: [3, 3]))
                    .allowsHitTesting(false)
                }
                Path { line in
                    for (index, band) in bands.enumerated() {
                        let position = plot.point(for: band)
                        if index == 0 { line.move(to: position) } else { line.addLine(to: position) }
                    }
                }
                .stroke(Color.accentColor, style: StrokeStyle(lineWidth: 2, lineCap: .round, lineJoin: .round))
                .allowsHitTesting(false)

                ForEach(bands) { band in
                    Circle()
                        .fill(Color.accentColor)
                        .frame(width: 12, height: 12)
                        .frame(width: 24, height: 24)
                        .contentShape(Rectangle())
                        .position(plot.point(for: band))
                        .gesture(DragGesture(minimumDistance: 0, coordinateSpace: .named(Self.plotSpace))
                            .onChanged { drag in
                                if isEditable { update(band.id, gain: plot.gain(at: drag.location.y)) }
                            })
                }
            }
            .coordinateSpace(name: Self.plotSpace)
        }
    }

    private func bandControls(_ band: EQBand) -> some View {
        let gain = Binding(get: {
            bands.first(where: { $0.id == band.id })?.gainDB ?? band.gainDB
        }, set: {
            update(band.id, gain: $0)
        })
        return HStack(spacing: 8) {
            Text(band.frequencyLabel)
                .foregroundStyle(.secondary)
                .frame(width: 65, alignment: .leading)
                .accessibilityHidden(true)
            Slider(value: gain, in: band.gainRange, step: band.gainStep) {
                Text("\(band.frequencyLabel) gain")
            }
            .labelsHidden()
            .accessibilityLabel("\(band.frequencyLabel) gain")
            .accessibilityValue("\(band.gainDB.formatted()) decibels")
            TextField("Gain", value: gain, format: .number.precision(.fractionLength(0...3)))
                .frame(width: 58)
                .textFieldStyle(.roundedBorder)
                .accessibilityLabel("\(band.frequencyLabel) gain in decibels")
            Text("dB")
                .foregroundStyle(.secondary)
                .accessibilityHidden(true)
        }
    }

    private func update(_ id: EQBand.ID, gain: Double) {
        guard isEditable, let index = bands.firstIndex(where: { $0.id == id }) else { return }
        bands[index].updateGain(gain)
    }
}

private struct EQPlot {
    let frame: CGRect
    let gainRange: ClosedRange<Double>
    let frequencyRange: ClosedRange<Double>

    init(bands: [EQBand], size: CGSize) {
        let gainLow = bands.map(\.gainRange.lowerBound).min() ?? 0
        let gainHigh = bands.map(\.gainRange.upperBound).max() ?? 0
        let frequencyLow = bands.map(\.frequencyHz).min() ?? 1
        let frequencyHigh = bands.map(\.frequencyHz).max() ?? 1
        gainRange = gainLow...gainHigh
        frequencyRange = log10(frequencyLow)...log10(frequencyHigh)
        frame = CGRect(x: 13, y: 13, width: max(1, size.width - 26), height: max(1, size.height - 26))
    }

    func point(for band: EQBand) -> CGPoint {
        let span = frequencyRange.upperBound - frequencyRange.lowerBound
        let fraction = span > 0 ? (log10(band.frequencyHz) - frequencyRange.lowerBound) / span : 0.5
        return CGPoint(x: frame.minX + frame.width * fraction, y: y(for: band.gainDB))
    }

    func y(for gain: Double) -> CGFloat {
        let span = gainRange.upperBound - gainRange.lowerBound
        guard span > 0 else { return frame.midY }
        return frame.maxY - frame.height * ((gain - gainRange.lowerBound) / span)
    }

    func gain(at y: CGFloat) -> Double {
        let fraction = max(0, min(1, (frame.maxY - y) / frame.height))
        return gainRange.lowerBound + fraction * (gainRange.upperBound - gainRange.lowerBound)
    }
}
