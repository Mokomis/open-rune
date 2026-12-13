// Generates the Open Rune app icons from the brand art (Resources/open-rune-mark.png and
// Resources/menu-background.png). The CMake build runs it into the build folder; nothing generated
// is committed. Manual use, from the repository root:
//   xcrun swift Apple/make_icons.swift <output>/Assets.xcassets     tvOS/iOS asset catalog
//   xcrun swift Apple/make_icons.swift --macos <output>/icon.png    1024 px macOS icon

import CoreGraphics
import Foundation
import ImageIO
import UniformTypeIdentifiers

let root = URL(fileURLWithPath: FileManager.default.currentDirectoryPath)
let macOSIcon = CommandLine.arguments.count > 2 && CommandLine.arguments[1] == "--macos"
    ? URL(fileURLWithPath: CommandLine.arguments[2]) : nil
let catalog = macOSIcon == nil && CommandLine.arguments.count > 1
    ? URL(fileURLWithPath: CommandLine.arguments[1])
    : root.appendingPathComponent("Assets.xcassets")

func load(_ path: String) -> CGImage {
    let url = root.appendingPathComponent(path)
    guard let source = CGImageSourceCreateWithURL(url as CFURL, nil),
          let image = CGImageSourceCreateImageAtIndex(source, 0, nil) else {
        fatalError("Cannot read \(path)")
    }
    return image
}

let mark = load("Resources/open-rune-mark.png")
let background = load("Resources/menu-background.png")
let charcoal = CGColor(red: 0.063, green: 0.071, blue: 0.075, alpha: 1)

func render(_ width: Int, _ height: Int, opaque: Bool, _ draw: (CGContext, CGRect) -> Void) -> CGImage {
    let info = opaque ? CGImageAlphaInfo.noneSkipLast.rawValue : CGImageAlphaInfo.premultipliedLast.rawValue
    guard let context = CGContext(data: nil, width: width, height: height, bitsPerComponent: 8, bytesPerRow: 0,
                                  space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: info) else {
        fatalError("Cannot create \(width)x\(height) context")
    }
    context.interpolationQuality = .high
    let rect = CGRect(x: 0, y: 0, width: width, height: height)
    if opaque {
        context.setFillColor(charcoal)
        context.fill(rect)
    }
    draw(context, rect)
    return context.makeImage()!
}

// Scale the image to cover the rect, aligned horizontally at `anchorX` (0 = left, 0.5 = centre).
func drawCover(_ image: CGImage, in rect: CGRect, context: CGContext, anchorX: CGFloat = 0.5) {
    let scale = max(rect.width / CGFloat(image.width), rect.height / CGFloat(image.height))
    let size = CGSize(width: CGFloat(image.width) * scale, height: CGFloat(image.height) * scale)
    let origin = CGPoint(x: rect.minX + (rect.width - size.width) * anchorX, y: rect.midY - size.height / 2)
    context.draw(image, in: CGRect(origin: origin, size: size))
}

func drawMark(in rect: CGRect, heightFraction: CGFloat, centerX: CGFloat, context: CGContext) {
    let side = rect.height * heightFraction
    context.draw(mark, in: CGRect(x: centerX - side / 2, y: rect.midY - side / 2, width: side, height: side))
}

func shade(_ rect: CGRect, alpha: CGFloat, context: CGContext) {
    context.setFillColor(CGColor(red: 0, green: 0, blue: 0, alpha: alpha))
    context.fill(rect)
}

func write(_ image: CGImage, _ relative: String) {
    write(image, to: catalog.appendingPathComponent(relative))
}

func write(_ image: CGImage, to url: URL) {
    let relative = url.lastPathComponent
    try! FileManager.default.createDirectory(at: url.deletingLastPathComponent(), withIntermediateDirectories: true)
    guard let destination = CGImageDestinationCreateWithURL(url as CFURL, UTType.png.identifier as CFString, 1, nil) else {
        fatalError("Cannot write \(relative)")
    }
    CGImageDestinationAddImage(destination, image, nil)
    CGImageDestinationFinalize(destination)
}

func writeJSON(_ object: Any, _ relative: String) {
    let url = catalog.appendingPathComponent(relative)
    try! FileManager.default.createDirectory(at: url.deletingLastPathComponent(), withIntermediateDirectories: true)
    let data = try! JSONSerialization.data(withJSONObject: object, options: [.prettyPrinted, .sortedKeys])
    try! data.write(to: url)
}

// The square artwork shared by the iOS and macOS icons: menu art, darkened, with the emblem.
func drawIconArt(in rect: CGRect, context: CGContext) {
    drawCover(background, in: rect, context: context, anchorX: 0.62)
    shade(rect, alpha: 0.55, context: context)
    drawMark(in: rect, heightFraction: 0.74, centerX: rect.midX, context: context)
}

// macOS: the artwork inside the standard rounded-square shape (824 px of a 1024 px canvas, with
// a soft shadow). macOS 26 places icons without that shape, such as the bare emblem, on a grey tile.
if let output = macOSIcon {
    write(render(1024, 1024, opaque: false) { context, rect in
        let tile = CGRect(x: 100, y: 100, width: 824, height: 824)
        let shape = CGPath(roundedRect: tile, cornerWidth: 185, cornerHeight: 185, transform: nil)
        context.saveGState()
        context.setShadow(offset: CGSize(width: 0, height: -10), blur: 28, color: CGColor(red: 0, green: 0, blue: 0, alpha: 0.35))
        context.addPath(shape)
        context.setFillColor(charcoal)
        context.fillPath()
        context.restoreGState()
        context.saveGState()
        context.addPath(shape)
        context.clip()
        drawIconArt(in: tile, context: context)
        context.restoreGState()
    }, to: output)
    exit(0)
}

let info: [String: Any] = ["author": "xcode", "version": 1]
writeJSON(["info": info], "Contents.json")

// iOS / iPadOS: one opaque 1024 px icon; actool derives the other sizes.
write(render(1024, 1024, opaque: true) { context, rect in
    drawIconArt(in: rect, context: context)
}, "AppIcon.appiconset/icon-1024.png")
writeJSON(["images": [["filename": "icon-1024.png", "idiom": "universal", "platform": "ios", "size": "1024x1024"]],
           "info": info], "AppIcon.appiconset/Contents.json")

// tvOS: layered icons (opaque back = menu art, transparent front = emblem) and Top Shelf images.
let brand = "App Icon & Top Shelf Image.brandassets"
writeJSON(["assets": [
    ["filename": "App Icon - App Store.imagestack", "idiom": "tv", "role": "primary-app-icon", "size": "1280x768"],
    ["filename": "App Icon.imagestack", "idiom": "tv", "role": "primary-app-icon", "size": "400x240"],
    ["filename": "Top Shelf Image Wide.imageset", "idiom": "tv", "role": "top-shelf-image-wide", "size": "2320x720"],
    ["filename": "Top Shelf Image.imageset", "idiom": "tv", "role": "top-shelf-image", "size": "1920x720"],
], "info": info], "\(brand)/Contents.json")

func iconStack(_ name: String, sizes: [(Int, Int, String)], idiom: String) {
    let stack = "\(brand)/\(name).imagestack"
    writeJSON(["info": info, "layers": [["filename": "Front.imagestacklayer"], ["filename": "Back.imagestacklayer"]]],
              "\(stack)/Contents.json")
    for layer in ["Front", "Back"] {
        let folder = "\(stack)/\(layer).imagestacklayer"
        writeJSON(["info": info], "\(folder)/Contents.json")
        var images: [[String: String]] = []
        for (width, height, scale) in sizes {
            let file = "\(layer.lowercased())-\(width)x\(height).png"
            let image = layer == "Back"
                ? render(width, height, opaque: true) { context, rect in
                    drawCover(background, in: rect, context: context, anchorX: 0.62)
                    shade(rect, alpha: 0.35, context: context)
                }
                : render(width, height, opaque: false) { context, rect in
                    drawMark(in: rect, heightFraction: 0.82, centerX: rect.midX, context: context)
                }
            write(image, "\(folder)/Content.imageset/\(file)")
            images.append(["filename": file, "idiom": idiom, "scale": scale])
        }
        writeJSON(["images": images, "info": info], "\(folder)/Content.imageset/Contents.json")
    }
}
iconStack("App Icon", sizes: [(400, 240, "1x"), (800, 480, "2x")], idiom: "tv")
iconStack("App Icon - App Store", sizes: [(1280, 768, "1x")], idiom: "tv-marketing")

func topShelf(_ name: String, sizes: [(Int, Int, String)]) {
    var images: [[String: String]] = []
    for (width, height, scale) in sizes {
        let file = "topshelf-\(width)x\(height).png"
        write(render(width, height, opaque: true) { context, rect in
            drawCover(background, in: rect, context: context, anchorX: 0.62)
            shade(rect, alpha: 0.3, context: context)
            drawMark(in: rect, heightFraction: 0.62, centerX: rect.minX + rect.height * 0.62, context: context)
        }, "\(brand)/\(name).imageset/\(file)")
        images.append(["filename": file, "idiom": "tv", "scale": scale])
    }
    writeJSON(["images": images, "info": info], "\(brand)/\(name).imageset/Contents.json")
}
topShelf("Top Shelf Image", sizes: [(1920, 720, "1x"), (3840, 1440, "2x")])
topShelf("Top Shelf Image Wide", sizes: [(2320, 720, "1x"), (4640, 1440, "2x")])

// Launch screen (UILaunchScreen in Info.plist): plain black. LaunchLogo is the emblem of the
// start-up loader (Apple/AppleLoader.mm).
writeJSON(["colors": [["idiom": "universal", "color": ["color-space": "srgb",
           "components": ["red": "0.000", "green": "0.000", "blue": "0.000", "alpha": "1.000"]]]],
           "info": info], "LaunchBackground.colorset/Contents.json")
// 256 pt on Apple TV (10-foot screen), 160 pt on iPad, 112 pt on the shorter iPhone screen.
var launchImages: [[String: String]] = []
for (idiom, points, scales) in [("tv", 256, [1, 2]), ("iphone", 112, [2, 3]), ("universal", 160, [1, 2])] {
    for scale in scales {
        let side = points * scale
        let file = "launch-logo-\(idiom)-\(side).png"
        write(render(side, side, opaque: false) { context, rect in
            drawMark(in: rect, heightFraction: 1.0, centerX: rect.midX, context: context)
        }, "LaunchLogo.imageset/\(file)")
        launchImages.append(["filename": file, "idiom": idiom, "scale": "\(scale)x"])
    }
}
writeJSON(["images": launchImages, "info": info], "LaunchLogo.imageset/Contents.json")

print("Wrote \(catalog.path)")
