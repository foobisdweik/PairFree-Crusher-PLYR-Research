import AppKit
import ResearchGraph

/// Frosted color treatments share the canvas backdrop and avoid per-node backdrop filters.
struct NodeGlass {
    let isDark: Bool
    let reduceTransparency: Bool
    let increaseContrast: Bool

    private var surface: NSColor {
        isDark ? NSColor(srgbRed: 0.17, green: 0.19, blue: 0.22, alpha: 1) :
            NSColor(srgbRed: 0.985, green: 0.99, blue: 1, alpha: 1)
    }

    func makeFace(size: CGSize) -> CGImage? {
        let pixels: CGFloat = 2
        guard size.width > 0, size.height > 0,
              let space = CGColorSpace(name: CGColorSpace.sRGB),
              let bitmap = CGContext(data: nil, width: Int(ceil(size.width * pixels)),
                                     height: Int(ceil(size.height * pixels)), bitsPerComponent: 8,
                                     bytesPerRow: 0, space: space,
                                     bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue) else { return nil }
        bitmap.scaleBy(x: pixels, y: pixels)
        let clip = CGPath(roundedRect: CGRect(origin: .zero, size: size),
                          cornerWidth: 9, cornerHeight: 9, transform: nil)
        bitmap.addPath(clip)
        bitmap.clip()
        let colors = [surface.withAlphaComponent(isDark ? 0.92 : 0.96).cgColor,
                      surface.withAlphaComponent(isDark ? 0.73 : 0.76).cgColor]
        guard let gradient = CGGradient(colorsSpace: space, colors: colors as CFArray, locations: nil) else {
            return nil
        }
        bitmap.drawLinearGradient(gradient, start: CGPoint(x: 0, y: size.height), end: .zero, options: [])
        return bitmap.makeImage()
    }

    var allowsFrost: Bool { !reduceTransparency && !increaseContrast }

    static func outline(for role: FlowNodeRole, frame: CGRect) -> NSBezierPath {
        if role != .decision {
            let radius: CGFloat = role == .entry ? 26 : 9
            return NSBezierPath(roundedRect: frame, xRadius: radius, yRadius: radius)
        }
        let path = NSBezierPath()
        let tip: CGFloat = 5
        path.move(to: CGPoint(x: frame.midX - tip, y: frame.minY))
        path.line(to: CGPoint(x: frame.midX + tip, y: frame.minY))
        path.line(to: CGPoint(x: frame.maxX, y: frame.midY - 2))
        path.line(to: CGPoint(x: frame.maxX, y: frame.midY + 2))
        path.line(to: CGPoint(x: frame.midX + tip, y: frame.maxY))
        path.line(to: CGPoint(x: frame.midX - tip, y: frame.maxY))
        path.line(to: CGPoint(x: frame.minX, y: frame.midY + 2))
        path.line(to: CGPoint(x: frame.minX, y: frame.midY - 2))
        path.close()
        return path
    }

    func draw(_ shape: NSBezierPath, frost: CGImage?, accent: NSColor,
              role: FlowNodeRole, colored: Bool, selected: Bool, scale: CGFloat, detailed: Bool) {
        let context = NSGraphicsContext.current?.cgContext
        let tint: CGFloat = selected ? 0.22 : role == .decision ? 0.17 : 0.10
        if detailed, selected || role == .decision {
            let bounds = shape.bounds.offsetBy(dx: 0, dy: 3)
            let shadow = Self.outline(for: role, frame: bounds)
            NSColor.black.withAlphaComponent(isDark ? 0.16 : 0.07).setFill()
            shadow.fill()
        }

        if detailed, role == .decision || role == .entry {
            let face = NSGradient(starting: surface.withAlphaComponent(0.96),
                                  ending: surface.withAlphaComponent(0.78))
            face?.draw(in: shape, angle: 90)
        } else if let frost, let context {
            context.saveGState()
            context.translateBy(x: 0, y: shape.bounds.minY + shape.bounds.maxY)
            context.scaleBy(x: 1, y: -1)
            context.interpolationQuality = .none
            context.draw(frost, in: shape.bounds)
            context.restoreGState()
        } else {
            let fill = colored && !increaseContrast ? surface.blended(withFraction: tint, of: accent) : nil
            (fill ?? surface).setFill()
            shape.fill()
        }
        if detailed, colored {
            accent.withAlphaComponent(tint).setFill()
            shape.fill()
        }
        if frost != nil, !selected {
            let highlight = NSBezierPath()
            let bounds = shape.bounds
            highlight.move(to: CGPoint(x: bounds.minX + 12, y: bounds.minY + 1.5))
            highlight.line(to: CGPoint(x: bounds.maxX - 12, y: bounds.minY + 1.5))
            NSColor.white.withAlphaComponent(isDark ? 0.18 : 0.7).setStroke()
            highlight.lineWidth = 0.8
            highlight.stroke()
        }

        accent.withAlphaComponent(selected || increaseContrast ? 1 : colored ? 0.68 : 0.36).setStroke()
        shape.lineWidth = selected ? 2.2 : max(increaseContrast ? 1.5 : 0.85, 0.55 / scale)
        if role == .reference { shape.setLineDash([4, 2], count: 2, phase: 0) }
        shape.stroke()
    }
}
