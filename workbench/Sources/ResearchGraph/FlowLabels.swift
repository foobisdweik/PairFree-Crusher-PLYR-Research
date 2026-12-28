/// Presentation labels for conditions documented in the map. The canonical graph
/// remains the authority for links and evidence, and the labels never run rules.
public struct FlowDecision: Equatable, Sendable {
    public let question: String
    public let detail: String
    let branches: [String: String]

    public static func forNode(_ id: String) -> FlowDecision? { documented[id] }

    private static let documented: [String: FlowDecision] = [
        "ev:grp1/89": .init(question: "Crusher gate on?", detail: "Off · level setter skipped",
                            branches: ["fn:0824CC5C": "Yes", "ram:0420F4A0": "Read gate"]),
        "fn:0824CC5C": .init(question: "Ramp needed?", detail: "Yes · target rises by 50+",
                           branches: ["fn:0824D104": "No · apply now", "ram:0420F4B0": "Store target"]),
        "fn:082455A4": .init(question: "Jack detected?", detail: "Hold flag can block vote set",
                           branches: ["fn:0824D6D8": "Yes · set vote", "fn:0824D700": "No · clear vote"]),
        "fn:082456A0": .init(question: "Handle jack event?", detail: "F323 = 0 blocks event 0x7D",
                           branches: ["fn:082454BC": "Write jack value", "fn:082455A4": "Route gate on"]),
        "fn:081DEF40": .init(question: "ULL state is 2?", detail: "Action 9 forwarding",
                           branches: ["fn:081E3DD0": "Yes"]),
        "ev:grp1/40": .init(question: "USB restart enabled?", detail: "Guard byte at 0x042479A6",
                          branches: ["fn:08245FFC": "Yes"])
    ]
}
