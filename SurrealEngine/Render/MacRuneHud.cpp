// macOS presentation of the default RuneHudLayout and RuneHudView artwork.
// Compiled without SurrealWidgets headers to avoid MacTypes.h Point/Rect/Size collisions.
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <CoreFoundation/CoreFoundation.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// Forward-declare only the minimal SurrealEngine types needed for DrawTile.
namespace {
constexpr uint32_t Gold = 0xffc8a56b, Ivory = 0xffeee8db;
constexpr uint32_t Colors[] = {0xffbd2429, 0xffc29a57, 0xff329ed6, 0xffe88e25, 0xff60c6c5};
constexpr int Width[] = {80, 80, 88, 330, 330, 360, 320, 180};
constexpr int Height[] = {255, 210, 240, 50, 50, 100, 32, 32};
constexpr float AnchorX[] = {.02f, .077f, .98f, .5f, .5f, .5f, .5f, .98f};
constexpr float AnchorY[] = {.07f, .07f, .07f, .95f, .88f, .065f, .015f, .015f};
constexpr const char* Names[] = {"Health", "Shield", "Rune power", "Bloodlust", "Air"};
constexpr uint32_t BitmapInfo = uint32_t(kCGBitmapByteOrder32Little) | uint32_t(kCGImageAlphaPremultipliedFirst);

void setFill(CGContextRef g, uint32_t argb) {
    CGContextSetRGBFillColor(g, ((argb >> 16) & 255) / 255.0, ((argb >> 8) & 255) / 255.0, (argb & 255) / 255.0, ((argb >> 24) & 255) / 255.0);
}
void setStroke(CGContextRef g, uint32_t argb, float width = 1.0f) {
    CGContextSetRGBStrokeColor(g, ((argb >> 16) & 255) / 255.0, ((argb >> 8) & 255) / 255.0, (argb & 255) / 255.0, ((argb >> 24) & 255) / 255.0);
    CGContextSetLineWidth(g, width);
}
void frame(CGContextRef g, int w, int h) {
    setFill(g, 0xe80d1112);
    CGContextFillRect(g, CGRectMake(0, 0, w, h));
    setFill(g, 0x332e3435);
    CGContextFillRect(g, CGRectMake(2, 2, w - 4, std::min(h / 3, 25)));
    setStroke(g, Gold, 1.2f);
    CGContextStrokeRect(g, CGRectMake(1, 1, w - 2, h - 2));
    const float knot[7][2] = {{2,17},{17,2},{23,2},{5,20},{5,11},{13,11},{13,4}};
    for (int c = 0; c < 4; ++c) {
        CGContextBeginPath(g);
        for (int j = 0; j < 7; ++j) {
            float px = (c % 2) ? (w - knot[j][0]) : knot[j][0];
            float py = (c / 2) ? (h - knot[j][1]) : knot[j][1];
            if (j == 0) CGContextMoveToPoint(g, px, py);
            else CGContextAddLineToPoint(g, px, py);
        }
        CGContextStrokePath(g);
    }
}
void icon(CGContextRef g, int i, float x, float y) {
    CGContextSaveGState(g);
    CGContextTranslateCTM(g, x, y);
    CGContextScaleCTM(g, 0.9f, 0.9f);
    setStroke(g, Gold, 1.3f);
    CGContextBeginPath(g);
    CGContextMoveToPoint(g, 0, -21); CGContextAddLineToPoint(g, 21, 0);
    CGContextAddLineToPoint(g, 0, 21); CGContextAddLineToPoint(g, -21, 0);
    CGContextClosePath(g);
    CGContextStrokePath(g);
    uint32_t tint = i == 2 ? 0xff85d5f8 : i == 3 ? 0xffffbe56 : 0xffdecb9e;
    if (i == 0) {
        setFill(g, tint);
        CGContextFillEllipseInRect(g, CGRectMake(-10, -12, 20, 20));
        CGContextFillRect(g, CGRectMake(-6, 4, 12, 9));
        setFill(g, 0xff101314);
        CGContextFillEllipseInRect(g, CGRectMake(-7, -5, 6, 6));
        CGContextFillEllipseInRect(g, CGRectMake(1, -5, 6, 6));
        CGContextBeginPath(g);
        CGContextMoveToPoint(g, 0, 2); CGContextAddLineToPoint(g, -2, 6); CGContextAddLineToPoint(g, 2, 6);
        CGContextClosePath(g);
        CGContextFillPath(g);
        setStroke(g, 0xff34291e, 1.0f);
        for (int t = -4; t <= 4; t += 4) {
            CGContextMoveToPoint(g, t, 8); CGContextAddLineToPoint(g, t, 13);
        }
        CGContextStrokePath(g);
    } else if (i == 1) {
        setStroke(g, tint, 2.0f);
        CGContextBeginPath(g);
        CGContextMoveToPoint(g, -11, -10); CGContextAddLineToPoint(g, 0, -14); CGContextAddLineToPoint(g, 11, -10);
        CGContextAddLineToPoint(g, 9, 5); CGContextAddLineToPoint(g, 0, 14); CGContextAddLineToPoint(g, -9, 5);
        CGContextClosePath(g);
        CGContextStrokePath(g);
        CGContextMoveToPoint(g, 0, -13); CGContextAddLineToPoint(g, 0, 13);
        CGContextStrokePath(g);
    } else if (i == 2) {
        setStroke(g, tint, 2.0f);
        CGContextBeginPath(g);
        CGContextMoveToPoint(g, -4, 15); CGContextAddLineToPoint(g, -4, -15);
        CGContextAddLineToPoint(g, 8, -7); CGContextAddLineToPoint(g, -4, 0);
        CGContextAddLineToPoint(g, 8, 6); CGContextAddLineToPoint(g, -4, 14);
        CGContextStrokePath(g);
    } else if (i == 3) {
        setFill(g, tint);
        CGContextBeginPath(g);
        CGContextMoveToPoint(g, 0, 15);
        CGContextAddCurveToPoint(g, -18, 8, -6, -1, -7, -9);
        CGContextAddLineToPoint(g, -1, -4);
        CGContextAddLineToPoint(g, 3, -16);
        CGContextAddCurveToPoint(g, 4, -4, 17, 4, 5, 14);
        CGContextClosePath(g);
        CGContextFillPath(g);
        setFill(g, 0xffffe1a4);
        CGContextFillEllipseInRect(g, CGRectMake(-3, 2, 7, 11));
    } else {
        setStroke(g, tint, 2.0f);
        CGContextStrokeEllipseInRect(g, CGRectMake(-8, -6, 16, 16));
        CGContextStrokeEllipseInRect(g, CGRectMake(5, -13, 6, 6));
        CGContextStrokeEllipseInRect(g, CGRectMake(-8, -15, 4, 4));
    }
    CGContextRestoreGState(g);
}
CGPathRef roundedPath(float x, float y, float w, float h, float radius) {
    float r = std::min(radius, std::min(w, h) * 0.5f);
    return CGPathCreateWithRoundedRect(CGRectMake(x, y, w, h), r, r, nullptr);
}
void meter(CGContextRef g, int i, int w, int h, int level) {
    bool vertical = i < 3;
    float x = vertical ? w * 0.5f - 10.0f : 57.0f;
    float y = vertical ? 76.0f : 26.0f;
    float mw = vertical ? 20.0f : float(w - 145);
    float mh = vertical ? float(h - 114) : 14.0f;
    CGPathRef outline = roundedPath(x, y, mw, mh, std::min(mw, mh) * 0.5f);
    setFill(g, 0xff080c0d);
    CGContextAddPath(g, outline);
    CGContextFillPath(g);

    uint32_t col = Colors[i];
    auto boost = [](int n) { return std::min(255, n * 135 / 100) / 255.0; };
    double r0 = ((col >> 16) & 255) / 255.0, g0 = ((col >> 8) & 255) / 255.0, b0 = (col & 255) / 255.0;
    double r1 = boost((col >> 16) & 255), g1 = boost((col >> 8) & 255), b1 = boost(col & 255);
    CGFloat comps[12] = { r0, g0, b0, 1.0, r1, g1, b1, 1.0, r0, g0, b0, 1.0 };
    CGFloat locs[3] = { 0.0, 0.5, 1.0 };
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGGradientRef grad = CGGradientCreateWithColorComponents(cs, comps, locs, 3);
    CGContextSaveGState(g);
    float ratio = level / 1000.0f;
    CGContextClipToRect(g, CGRectMake(
        x + 2.0f,
        y + 2.0f + (vertical ? (mh - 4.0f) * (1.0f - ratio) : 0.0f),
        (mw - 4.0f) * (vertical ? 1.0f : ratio),
        (mh - 4.0f) * (vertical ? ratio : 1.0f)));
    CGPathRef fill = roundedPath(x + 2.0f, y + 2.0f, mw - 4.0f, mh - 4.0f, 4.0f);
    CGContextAddPath(g, fill);
    CGContextClip(g);
    CGContextDrawLinearGradient(g, grad, CGPointMake(x, y), CGPointMake(x + (vertical ? mw : 0), y + (vertical ? 0 : mh)), 0);
    CGContextRestoreGState(g);
    CGPathRelease(fill);
    CGGradientRelease(grad);
    CGColorSpaceRelease(cs);

    setStroke(g, Gold, 1.0f);
    CGContextAddPath(g, outline);
    CGContextStrokePath(g);
    CGPathRelease(outline);
}
CFAttributedStringRef makeAttrString(const std::string& text, float size, uint32_t argb, bool center) {
    CFStringRef str = CFStringCreateWithBytes(kCFAllocatorDefault, reinterpret_cast<const UInt8*>(text.data()), text.size(), kCFStringEncodingUTF8, false);
    if (!str) str = CFSTR("");
    CTFontRef font = CTFontCreateWithName(CFSTR("HelveticaNeue"), size, nullptr);
    if (!font) font = CTFontCreateUIFontForLanguage(kCTFontUIFontSystem, size, nullptr);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGFloat rgba[4] = { ((argb >> 16) & 255) / 255.0, ((argb >> 8) & 255) / 255.0, (argb & 255) / 255.0, ((argb >> 24) & 255) / 255.0 };
    CGColorRef color = CGColorCreate(cs, rgba);
    CTTextAlignment align = center ? kCTTextAlignmentCenter : kCTTextAlignmentLeft;
    CTLineBreakMode wrap = kCTLineBreakByWordWrapping;
    CTParagraphStyleSetting settings[2] = {
        { kCTParagraphStyleSpecifierAlignment, sizeof(align), &align },
        { kCTParagraphStyleSpecifierLineBreakMode, sizeof(wrap), &wrap }
    };
    CTParagraphStyleRef para = CTParagraphStyleCreate(settings, 2);
    const void* keys[3] = { kCTFontAttributeName, kCTForegroundColorAttributeName, kCTParagraphStyleAttributeName };
    const void* vals[3] = { font, color, para };
    CFDictionaryRef attrs = CFDictionaryCreate(kCFAllocatorDefault, keys, vals, 3, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFAttributedStringRef attr = CFAttributedStringCreate(kCFAllocatorDefault, str, attrs);
    CFRelease(attrs);
    CFRelease(para);
    CGColorRelease(color);
    CGColorSpaceRelease(cs);
    CFRelease(font);
    CFRelease(str);
    return attr;
}
float measureTextHeight(const std::string& text, float size, float maxWidth, bool center) {
    CFAttributedStringRef attr = makeAttrString(text, size, Ivory, center);
    CTFramesetterRef fs = CTFramesetterCreateWithAttributedString(attr);
    CGSize fit = CTFramesetterSuggestFrameSizeWithConstraints(fs, CFRangeMake(0, 0), nullptr, CGSizeMake(maxWidth, 10000.0), nullptr);
    CFRelease(fs);
    CFRelease(attr);
    return float(fit.height);
}
void label(CGContextRef g, const std::string& text, float size, float x, float y, float w, float h, bool center = true, uint32_t color = Ivory) {
    if (text.empty()) return;
    CFAttributedStringRef attr = makeAttrString(text, size, color, center);
    CTFramesetterRef fs = CTFramesetterCreateWithAttributedString(attr);
    CGSize fit = CTFramesetterSuggestFrameSizeWithConstraints(fs, CFRangeMake(0, 0), nullptr, CGSizeMake(w, h), nullptr);
    float dy = std::max(0.0f, (h - float(fit.height)) * 0.5f);
    CGContextSaveGState(g);
    CGContextTranslateCTM(g, x, y + h);
    CGContextScaleCTM(g, 1.0, -1.0);
    CGContextSetTextMatrix(g, CGAffineTransformIdentity);
    CGPathRef path = CGPathCreateWithRect(CGRectMake(0, 0, w, std::max(1.0f, h - dy)), nullptr);
    CTFrameRef frameRef = CTFramesetterCreateFrame(fs, CFRangeMake(0, 0), path, nullptr);
    CTFrameDraw(frameRef, g);
    CFRelease(frameRef);
    CGPathRelease(path);
    CGContextRestoreGState(g);
    CFRelease(fs);
    CFRelease(attr);
}
} // namespace

// Rasterization entrypoints called from MacRuneHudDraw.cpp (which has SurrealEngine headers).
namespace MacRuneHudRaster {
void paintTile(int i, const std::string& caption, int level, float rasterScale,
               int mipW, int mipH, uint8_t* pixels, int& outPaintedH) {
    int w = Width[i], h = Height[i];
    const int capacity = i == 5 ? 920 : h;
    std::memset(pixels, 0, size_t(mipW) * mipH * 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef g = CGBitmapContextCreate(pixels, mipW, mipH, 8, mipW * 4, cs, BitmapInfo);
    CGColorSpaceRelease(cs);
    if (!g) { outPaintedH = h; return; }
    CGContextTranslateCTM(g, 0, mipH);
    CGContextScaleCTM(g, rasterScale, -rasterScale);
    CGContextSetAllowsAntialiasing(g, true);
    CGContextSetShouldAntialias(g, true);
    CGContextSetShouldSmoothFonts(g, true);

    float size = i == 5 ? 20.0f : 17.0f;
    if (i == 5 || i == 6 || i == 7) {
        for (;;) {
            float mh = measureTextHeight(caption, size, float(w - 20), true);
            if (i == 5) {
                h = std::clamp(int(std::ceil(mh)) + 18, 44, capacity);
                if (mh <= capacity - 18) break;
            } else if (mh <= h - 4) break;
            if (size <= 10.0f) break;
            size -= 1.0f;
        }
    }
    frame(g, w, h);
    if (i < 5) {
        bool vertical = i < 3;
        icon(g, i, vertical ? w * 0.5f : 26.0f, vertical ? 29.0f : 25.0f);
        if (vertical) {
            label(g, Names[i], i == 2 ? 13.0f : 17.0f, 0, 44, float(w), 24, true);
            label(g, caption, 14.0f, 0, float(h - 32), float(w), 24, true);
        } else {
            label(g, Names[i], 18.0f, 57, 0, 150, 23, false);
            label(g, caption, 16.0f, float(w - 85), 12, 82, 32, true);
        }
        meter(g, i, w, h, level);
    } else {
        label(g, caption, size, 8, 2, float(w - 16), float(h - 4), true);
    }
    CGContextRelease(g);
    outPaintedH = h;
}

void paintDeathOverlay(bool multiplayer, bool hovered, float rasterScale,
                       int mipW, int mipH, uint8_t* pixels) {
    // Matches Android's centered Respawn button (MainActivity.java: 240x64, 0xdd101314 fill, 2dp gold stroke, 6dp radius, 22sp gold text).
    const float w = 240.0f, h = 64.0f;
    std::memset(pixels, 0, size_t(mipW) * mipH * 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef g = CGBitmapContextCreate(pixels, mipW, mipH, 8, mipW * 4, cs, BitmapInfo);
    CGColorSpaceRelease(cs);
    if (!g) return;
    CGContextTranslateCTM(g, 0, mipH);
    CGContextScaleCTM(g, rasterScale, -rasterScale);
    CGContextSetAllowsAntialiasing(g, true);
    CGContextSetShouldAntialias(g, true);
    CGPathRef box = roundedPath(1.5f, 1.5f, w - 3.0f, h - 3.0f, 6.0f);
    setFill(g, hovered ? 0xee1c2224 : 0xdd101314);
    CGContextAddPath(g, box);
    CGContextFillPath(g);
    setStroke(g, hovered ? 0xffe8c27a : Gold, 2.0f);
    CGContextAddPath(g, box);
    CGContextStrokePath(g);
    CGPathRelease(box);
    label(g, multiplayer ? "Respawn" : "Retry checkpoint", 22.0f, 8.0f, 0.0f, w - 16.0f, h, true, hovered ? 0xffe8c27a : Gold);
    CGContextRelease(g);
}
} // namespace MacRuneHudRaster
