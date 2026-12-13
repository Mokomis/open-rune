#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace MacRuneHudRaster {
void paintTile(int i, const std::string& caption, int level, float rasterScale,
               int mipW, int mipH, uint8_t* pixels, int& outPaintedH);
void paintDeathOverlay(bool multiplayer, bool hovered, float rasterScale,
                       int mipW, int mipH, uint8_t* pixels);
}

namespace MacRuneHud {
struct Tile {
    UnrealMipmap mip;
    std::string caption;
    int level = -1, paintedHeight = 0;
    float rasterScale = 0;
};
constexpr int Width[] = {80, 80, 88, 330, 330, 360, 320, 180};
constexpr int Height[] = {255, 210, 240, 50, 50, 100, 32, 32};
constexpr float AnchorX[] = {.02f, .077f, .98f, .5f, .5f, .5f, .5f, .98f};
constexpr float AnchorY[] = {.07f, .07f, .07f, .95f, .88f, .065f, .015f, .015f};

inline void draw(RenderSubsystem& render, int width, int height, const std::array<float, 12>& stats,
                 const std::string& message, const std::string& counter, const std::string& score) {
    static std::array<Tile, 8> tiles;
    if (width <= 0 || height <= 0) return;
    float hudScale = std::clamp(RuneHud::ScalePercent.load(), 50, 200) / 100.0f;
    float scale = std::min(width / 1536.0f, height / 1024.0f) * hudScale;
    for (int i = 0; i < 8; i++) {
        int level = 0;
        std::string caption;
        if (i < 5) {
            if (!(int(stats[0]) & (1 << i))) continue;
            float value = std::max(0.0f, stats[1 + 2 * i]), maximum = std::max(1.0f, stats[2 + 2 * i]);
            level = int(std::lround(std::clamp(value / maximum, 0.0f, 1.0f) * 1000));
            caption = i >= 3 ? std::to_string(int(std::lround(value / maximum * 100))) + "%" :
                std::to_string(int(std::lround(value))) + " / " + std::to_string(int(std::lround(maximum)));
        } else {
            caption = i == 5 ? message : i == 6 ? counter : score;
            if (caption.empty()) continue;
            if (i == 7) caption = "Score  " + caption;
        }
        Tile& tile = tiles[i];
        float rasterScale = std::min(scale, i == 5 ? 1.0f : 2.0f);
        bool changed = tile.caption != caption || tile.level != level || tile.rasterScale != rasterScale;
        if (changed) {
            const int capacity = i == 5 ? 920 : Height[i], s = i == 5 ? 1 : 2;
            tile.mip.Width = Width[i] * s;
            tile.mip.Height = capacity * s;
            tile.mip.Data.resize(size_t(tile.mip.Width) * tile.mip.Height * 4);
            MacRuneHudRaster::paintTile(i, caption, level, rasterScale, tile.mip.Width, tile.mip.Height, tile.mip.Data.data(), tile.paintedHeight);
            tile.caption = caption; tile.level = level; tile.rasterScale = rasterScale;
        }
        TextureInfo tex;
        tex.CacheID = uint64_t(uintptr_t(&tile));
        tex.Format = TextureFormat::BGRA8;
        tex.Mips = &tile.mip;
        tex.NumMips = 1;
        tex.USize = tile.mip.Width;
        tex.VSize = tile.mip.Height;
        tex.bRealtimeChanged = changed;
        float x = 10 * scale + AnchorX[i] * std::max(0.0f, width - (20 + Width[i]) * scale);
        float y = 10 * scale + AnchorY[i] * std::max(0.0f, height - (20 + Height[i]) * scale);
        render.DrawTile(tex, std::round(x), std::round(y), Width[i] * scale, tile.paintedHeight * scale, 0, 0,
                        Width[i] * rasterScale, tile.paintedHeight * rasterScale, 1, vec4(1), vec4(0), PF_Highlighted);
    }
}
inline void drawDeathOverlay(RenderSubsystem& render, int width, int height, bool multiplayer, bool hovered) {
    static Tile tile;
    if (width <= 0 || height <= 0) return;
    const int w = 240, h = 64;
    float scale = std::min(width / 1536.0f, height / 1024.0f);
    float rasterScale = std::min(scale, 2.0f);
    std::string key = std::string(multiplayer ? "mp:" : "sp:") + (hovered ? "1" : "0");
    bool changed = tile.caption != key || tile.rasterScale != rasterScale;
    if (changed) {
        tile.mip.Width = w * 2;
        tile.mip.Height = h * 2;
        tile.mip.Data.resize(size_t(tile.mip.Width) * tile.mip.Height * 4);
        MacRuneHudRaster::paintDeathOverlay(multiplayer, hovered, rasterScale, tile.mip.Width, tile.mip.Height, tile.mip.Data.data());
        tile.caption = key; tile.paintedHeight = h; tile.rasterScale = rasterScale;
    }
    TextureInfo tex;
    tex.CacheID = uint64_t(uintptr_t(&tile));
    tex.Format = TextureFormat::BGRA8;
    tex.Mips = &tile.mip;
    tex.NumMips = 1;
    tex.USize = tile.mip.Width;
    tex.VSize = tile.mip.Height;
    tex.bRealtimeChanged = changed;
    float x = (width - w * scale) * 0.5f;
    float y = (height - h * scale) * 0.5f;
    render.DrawTile(tex, std::round(x), std::round(y), w * scale, h * scale, 0, 0,
                    w * rasterScale, h * rasterScale, 1, vec4(1), vec4(0), PF_Highlighted);
}
}
