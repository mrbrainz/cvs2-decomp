// HD pipeline text check helper (P136): recognise text in PNG files with the macOS Vision framework (local, no
// network). hd_post.py compiles this once per machine (swiftc -O) into the worker cache and calls it per candidate.
// Usage: hd_ocr IMAGE...   one JSON line per image: {"file", "lines": [{"text", "conf", "box": [x, y, w, h]}]}
import AppKit
import Foundation
import Vision

for path in CommandLine.arguments.dropFirst() {
    guard let img = NSImage(contentsOfFile: path),
          let cg = img.cgImage(forProposedRect: nil, context: nil, hints: nil) else {
        print("{\"file\": \"\(path)\", \"error\": \"cannot load\"}")
        continue
    }
    let req = VNRecognizeTextRequest()
    req.recognitionLevel = .accurate
    req.usesLanguageCorrection = false   // compare letters as drawn, not as a dictionary would like them
    req.recognitionLanguages = ["en-US", "ja-JP"]
    do {
        try VNImageRequestHandler(cgImage: cg, options: [:]).perform([req])
    } catch {
        print("{\"file\": \"\(path)\", \"error\": \"vision failed\"}")
        continue
    }
    let lines = (req.results ?? []).compactMap { o -> [String: Any]? in
        guard let t = o.topCandidates(1).first else { return nil }
        let b = o.boundingBox
        return ["text": t.string, "conf": Double(t.confidence), "box": [b.minX, b.minY, b.width, b.height].map { Double($0) }]
    }
    let d = try! JSONSerialization.data(withJSONObject: ["file": path, "lines": lines])
    print(String(data: d, encoding: .utf8)!)
}
