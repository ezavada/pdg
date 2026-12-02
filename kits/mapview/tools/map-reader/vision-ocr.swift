import Foundation
import Vision
import AppKit
let url=URL(fileURLWithPath:CommandLine.arguments[1])
let handler=VNImageRequestHandler(url:url,options:[:])
let request=VNRecognizeTextRequest()
request.recognitionLevel = .accurate
request.usesLanguageCorrection = false
request.recognitionLanguages = ["en-US"]
request.minimumTextHeight = 0.002
try handler.perform([request])
let lines = (request.results ?? []).compactMap { item -> [String:Any]? in
 guard let text=item.topCandidates(1).first else {return nil}
 let b=item.boundingBox
 return ["text":text.string,"confidence":text.confidence,"box":[b.minX,1-b.maxY,b.width,b.height]]
}
let data=try JSONSerialization.data(withJSONObject:lines,options:[.prettyPrinted,.sortedKeys])
try data.write(to: URL(fileURLWithPath:CommandLine.arguments[2]))
