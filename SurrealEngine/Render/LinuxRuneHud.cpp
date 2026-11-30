// Linux Cairo presentation of the default RuneHudLayout and RuneHudView artwork.
// Produces identical premultiplied BGRA8 tiles to MacRuneHud.cpp and Android's RuneHudView.
#include <cairo/cairo.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

namespace {
constexpr uint32_t Gold = 0xffc8a56b, Ivory = 0xffeee8db;
constexpr uint32_t Colors[] = {0xffbd2429, 0xffc29a57, 0xff329ed6, 0xffe88e25, 0xff60c6c5};
constexpr int Width[] = {80, 80, 88, 330, 330, 360, 320, 180};
constexpr int Height[] = {255, 210, 240, 50, 50, 100, 32, 32};
constexpr const char* Names[] = {"Health", "Shield", "Rune power", "Bloodlust", "Air"};
constexpr double Pi = 3.14159265358979323846;

void setColor(cairo_t* g, uint32_t argb) {
    cairo_set_source_rgba(g,
        ((argb >> 16) & 255) / 255.0,
        ((argb >> 8) & 255) / 255.0,
        (argb & 255) / 255.0,
        ((argb >> 24) & 255) / 255.0);
}

void roundedRect(cairo_t* g, double x, double y, double w, double h, double radius) {
    double r = std::min(radius, std::min(w, h) * 0.5);
    cairo_new_sub_path(g);
    cairo_arc(g, x + w - r, y + r, r, -Pi * 0.5, 0.0);
    cairo_arc(g, x + w - r, y + h - r, r, 0.0, Pi * 0.5);
    cairo_arc(g, x + r, y + h - r, r, Pi * 0.5, Pi);
    cairo_arc(g, x + r, y + r, r, Pi, Pi * 1.5);
    cairo_close_path(g);
}

void drawEllipse(cairo_t* g, double x, double y, double w, double h, bool fill) {
    cairo_save(g);
    cairo_translate(g, x + w * 0.5, y + h * 0.5);
    cairo_scale(g, w * 0.5, h * 0.5);
    cairo_arc(g, 0.0, 0.0, 1.0, 0.0, 2.0 * Pi);
    cairo_restore(g);
    if (fill) cairo_fill(g);
    else cairo_stroke(g);
}

void frame(cairo_t* g, int w, int h) {
    setColor(g, 0xe80d1112);
    cairo_rectangle(g, 0, 0, w, h);
    cairo_fill(g);

    setColor(g, 0x332e3435);
    cairo_rectangle(g, 2, 2, w - 4, std::min(h / 3, 25));
    cairo_fill(g);

    setColor(g, Gold);
    cairo_set_line_width(g, 1.2);
    cairo_rectangle(g, 1, 1, w - 2, h - 2);
    cairo_stroke(g);

    const double knot[7][2] = {{2,17},{17,2},{23,2},{5,20},{5,11},{13,11},{13,4}};
    for (int c = 0; c < 4; ++c) {
        for (int j = 0; j < 7; ++j) {
            double px = (c % 2) ? (w - knot[j][0]) : knot[j][0];
            double py = (c / 2) ? (h - knot[j][1]) : knot[j][1];
            if (j == 0) cairo_move_to(g, px, py);
            else cairo_line_to(g, px, py);
        }
        cairo_stroke(g);
    }
}

void icon(cairo_t* g, int i, double x, double y) {
    cairo_save(g);
    cairo_translate(g, x, y);
    cairo_scale(g, 0.9, 0.9);
    setColor(g, Gold);
    cairo_set_line_width(g, 1.3);
    cairo_move_to(g, 0, -21);
    cairo_line_to(g, 21, 0);
    cairo_line_to(g, 0, 21);
    cairo_line_to(g, -21, 0);
    cairo_close_path(g);
    cairo_stroke(g);

    uint32_t tint = i == 2 ? 0xff85d5f8 : i == 3 ? 0xffffbe56 : 0xffdecb9e;
    if (i == 0) {
        setColor(g, tint);
        drawEllipse(g, -10, -12, 20, 20, true);
        cairo_rectangle(g, -6, 4, 12, 9);
        cairo_fill(g);
        setColor(g, 0xff101314);
        drawEllipse(g, -7, -5, 6, 6, true);
        drawEllipse(g, 1, -5, 6, 6, true);
        cairo_move_to(g, 0, 2);
        cairo_line_to(g, -2, 6);
        cairo_line_to(g, 2, 6);
        cairo_close_path(g);
        cairo_fill(g);
        setColor(g, 0xff34291e);
        cairo_set_line_width(g, 1.0);
        for (int t = -4; t <= 4; t += 4) {
            cairo_move_to(g, t, 8);
            cairo_line_to(g, t, 13);
        }
        cairo_stroke(g);
    } else if (i == 1) {
        setColor(g, tint);
        cairo_set_line_width(g, 2.0);
        cairo_move_to(g, -11, -10);
        cairo_line_to(g, 0, -14);
        cairo_line_to(g, 11, -10);
        cairo_line_to(g, 9, 5);
        cairo_line_to(g, 0, 14);
        cairo_line_to(g, -9, 5);
        cairo_close_path(g);
        cairo_stroke(g);
        cairo_move_to(g, 0, -13);
        cairo_line_to(g, 0, 13);
        cairo_stroke(g);
    } else if (i == 2) {
        setColor(g, tint);
        cairo_set_line_width(g, 2.0);
        cairo_move_to(g, -4, 15);
        cairo_line_to(g, -4, -15);
        cairo_line_to(g, 8, -7);
        cairo_line_to(g, -4, 0);
        cairo_line_to(g, 8, 6);
        cairo_line_to(g, -4, 14);
        cairo_stroke(g);
    } else if (i == 3) {
        setColor(g, tint);
        cairo_move_to(g, 0, 15);
        cairo_curve_to(g, -18, 8, -6, -1, -7, -9);
        cairo_line_to(g, -1, -4);
        cairo_line_to(g, 3, -16);
        cairo_curve_to(g, 4, -4, 17, 4, 5, 14);
        cairo_close_path(g);
        cairo_fill(g);
        setColor(g, 0xffffe1a4);
        drawEllipse(g, -3, 2, 7, 11, true);
    } else {
        setColor(g, tint);
        cairo_set_line_width(g, 2.0);
        drawEllipse(g, -8, -6, 16, 16, false);
        drawEllipse(g, 5, -13, 6, 6, false);
        drawEllipse(g, -8, -15, 4, 4, false);
    }
    cairo_restore(g);
}

void meter(cairo_t* g, int i, int w, int h, int level) {
    bool vertical = i < 3;
    double x = vertical ? w * 0.5 - 10.0 : 57.0;
    double y = vertical ? 76.0 : 26.0;
    double mw = vertical ? 20.0 : double(w - 145);
    double mh = vertical ? double(h - 114) : 14.0;
    double radius = std::min(mw, mh) * 0.5;

    setColor(g, 0xff080c0d);
    roundedRect(g, x, y, mw, mh, radius);
    cairo_fill(g);

    uint32_t col = Colors[i];
    auto boost = [](int n) { return std::min(255, n * 135 / 100) / 255.0; };
    double r0 = ((col >> 16) & 255) / 255.0, g0 = ((col >> 8) & 255) / 255.0, b0 = (col & 255) / 255.0;
    double r1 = boost((col >> 16) & 255), g1 = boost((col >> 8) & 255), b1 = boost(col & 255);
    cairo_pattern_t* grad = cairo_pattern_create_linear(x, y, x + (vertical ? mw : 0.0), y + (vertical ? 0.0 : mh));
    cairo_pattern_add_color_stop_rgba(grad, 0.0, r0, g0, b0, 1.0);
    cairo_pattern_add_color_stop_rgba(grad, 0.5, r1, g1, b1, 1.0);
    cairo_pattern_add_color_stop_rgba(grad, 1.0, r0, g0, b0, 1.0);

    cairo_save(g);
    double ratio = level / 1000.0;
    cairo_rectangle(g,
        x + 2.0,
        y + 2.0 + (vertical ? (mh - 4.0) * (1.0 - ratio) : 0.0),
        (mw - 4.0) * (vertical ? 1.0 : ratio),
        (mh - 4.0) * (vertical ? ratio : 1.0));
    cairo_clip(g);
    roundedRect(g, x + 2.0, y + 2.0, mw - 4.0, mh - 4.0, 4.0);
    cairo_set_source(g, grad);
    cairo_fill(g);
    cairo_restore(g);
    cairo_pattern_destroy(grad);

    setColor(g, Gold);
    cairo_set_line_width(g, 1.0);
    roundedRect(g, x, y, mw, mh, radius);
    cairo_stroke(g);
}

std::vector<std::string> wrapLines(cairo_t* g, const std::string& text, double size, double maxWidth) {
    cairo_select_font_face(g, "sans-serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(g, size);
    std::vector<std::string> lines;
    std::istringstream paragraphs(text);
    std::string para;
    while (std::getline(paragraphs, para)) {
        if (para.empty()) {
            lines.emplace_back();
            continue;
        }
        std::istringstream words(para);
        std::string word, current;
        while (words >> word) {
            std::string candidate = current.empty() ? word : current + " " + word;
            cairo_text_extents_t ext{};
            cairo_text_extents(g, candidate.c_str(), &ext);
            if (!current.empty() && ext.x_advance > maxWidth) {
                lines.push_back(current);
                current = word;
            } else {
                current = candidate;
            }
        }
        if (!current.empty()) lines.push_back(current);
    }
    return lines;
}

float measureTextHeight(cairo_t* g, const std::string& text, float size, float maxWidth) {
    auto lines = wrapLines(g, text, size, maxWidth);
    cairo_font_extents_t fe{};
    cairo_font_extents(g, &fe);
    double lineH = std::max(double(size) * 1.25, fe.height);
    return float(lines.size() * lineH);
}

void label(cairo_t* g, const std::string& text, float size, float x, float y, float w, float h, bool center = true, uint32_t color = Ivory) {
    if (text.empty()) return;
    auto lines = wrapLines(g, text, size, w);
    if (lines.empty()) return;
    cairo_font_extents_t fe{};
    cairo_font_extents(g, &fe);
    double lineH = std::max(double(size) * 1.25, fe.height);
    double totalH = lines.size() * lineH;
    double startY = y + std::max(0.0, (h - totalH) * 0.5) + fe.ascent;
    setColor(g, color);
    cairo_save(g);
    cairo_rectangle(g, x, y, w, h);
    cairo_clip(g);
    for (size_t idx = 0; idx < lines.size(); ++idx) {
        const auto& line = lines[idx];
        if (line.empty()) continue;
        cairo_text_extents_t ext{};
        cairo_text_extents(g, line.c_str(), &ext);
        double lx = center ? (x + (w - ext.x_advance) * 0.5) : double(x);
        cairo_move_to(g, lx, startY + idx * lineH);
        cairo_show_text(g, line.c_str());
    }
    cairo_restore(g);
}
} // namespace

namespace MacRuneHudRaster {
void paintTile(int i, const std::string& caption, int level, float rasterScale,
               int mipW, int mipH, uint8_t* pixels, int& outPaintedH) {
    int w = Width[i], h = Height[i];
    const int capacity = i == 5 ? 920 : h;
    std::memset(pixels, 0, size_t(mipW) * mipH * 4);
    cairo_surface_t* surf = cairo_image_surface_create_for_data(
        pixels, CAIRO_FORMAT_ARGB32, mipW, mipH, mipW * 4);
    if (!surf || cairo_surface_status(surf) != CAIRO_STATUS_SUCCESS) {
        if (surf) cairo_surface_destroy(surf);
        outPaintedH = h;
        return;
    }
    cairo_t* g = cairo_create(surf);
    cairo_scale(g, rasterScale, rasterScale);
    cairo_set_antialias(g, CAIRO_ANTIALIAS_BEST);

    float size = i == 5 ? 20.0f : 17.0f;
    if (i == 5 || i == 6 || i == 7) {
        for (;;) {
            float mh = measureTextHeight(g, caption, size, float(w - 20));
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
        icon(g, i, vertical ? w * 0.5 : 26.0, vertical ? 29.0 : 25.0);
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

    cairo_surface_flush(surf);
    cairo_destroy(g);
    cairo_surface_destroy(surf);
    outPaintedH = h;
}

void paintDeathOverlay(bool multiplayer, bool hovered, float rasterScale,
                       int mipW, int mipH, uint8_t* pixels) {
    const float w = 240.0f, h = 64.0f;
    std::memset(pixels, 0, size_t(mipW) * mipH * 4);
    cairo_surface_t* surf = cairo_image_surface_create_for_data(
        pixels, CAIRO_FORMAT_ARGB32, mipW, mipH, mipW * 4);
    if (!surf || cairo_surface_status(surf) != CAIRO_STATUS_SUCCESS) {
        if (surf) cairo_surface_destroy(surf);
        return;
    }
    cairo_t* g = cairo_create(surf);
    cairo_scale(g, rasterScale, rasterScale);
    cairo_set_antialias(g, CAIRO_ANTIALIAS_BEST);

    setColor(g, hovered ? 0xee1c2224 : 0xdd101314);
    roundedRect(g, 1.5, 1.5, w - 3.0, h - 3.0, 6.0);
    cairo_fill(g);

    setColor(g, hovered ? 0xffe8c27a : Gold);
    cairo_set_line_width(g, 2.0);
    roundedRect(g, 1.5, 1.5, w - 3.0, h - 3.0, 6.0);
    cairo_stroke(g);

    label(g, multiplayer ? "Respawn" : "Retry checkpoint", 22.0f, 8.0f, 0.0f, w - 16.0f, h, true, hovered ? 0xffe8c27a : Gold);

    cairo_surface_flush(surf);
    cairo_destroy(g);
    cairo_surface_destroy(surf);
}
} // namespace MacRuneHudRaster
