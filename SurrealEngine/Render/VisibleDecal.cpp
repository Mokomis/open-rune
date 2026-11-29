
#include "Precomp.h"
#include "VisibleDecal.h"
#include "VisibleFrame.h"
#include "RenderSubsystem.h"
#include "RenderDevice/RenderDevice.h"
#include "Packages/Engine/Resources/Level/UModel.h"
#include "Packages/Engine/Resources/UPalette.h"
#include "Packages/Core/UClass.h"
#include "Packages/Engine/Actors/UDecal.h"
#include "Packages/Engine/Actors/Pawn/UPawn.h"
#include "Engine.h"
#include "RuneBreath.h"
#include "Packages/Engine/Resources/Level/ULevel.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <memory>

namespace {
bool IsBloodDecal(UDecal* decal) {
	if (!decal || !decal->Class) return false;
	std::string name = decal->Class->Name.ToString();
	for (auto& c : name) c = char(std::tolower(static_cast<unsigned char>(c)));
	if (name.find("green") != std::string::npos || name.find("sark") != std::string::npos) return false;
	return name.find("blood") != std::string::npos;
}
bool IsUndeadDecal(UDecal* decal) {
	static ULevel* cachedLevel = nullptr;
	static std::map<UDecal*, bool> cache;
	if (!engine || !engine->Level) return false;
	if (cachedLevel != engine->Level) { cachedLevel = engine->Level; cache.clear(); }
	auto it = cache.find(decal);
	if (it != cache.end()) return it->second;
	bool ichor = RuneBreath::IchorUndead(decal->Owner()) || RuneBreath::IchorUndead(decal->Instigator());
	if (!ichor) {
		float bestDist = 140.f * 140.f;
		UActor* closest = nullptr;
		for (auto* a : engine->Level->Actors) {
			if (!a || a->bDeleteMe() || a->bHidden()) continue;
			if (!a->IsA("Pawn") && !a->IsA("Carcass")) continue;
			vec3 d = a->Location() - decal->Location();
			float d2 = dot(d, d);
			if (d2 < bestDist) { bestDist = d2; closest = a; }
		}
		if (closest && RuneBreath::IchorUndead(closest)) ichor = true;
	}
	if (cache.size() > 512) cache.clear();
	cache[decal] = ichor;
	return ichor;
}
void ApplyIchorDecalPalette(TextureInfo& texinfo, uint32_t flags) {
	if (!texinfo.Palette || texinfo.Format != TextureFormat::P8 || !(flags & PF_Modulated)) return;
	static std::map<UTexture*, std::unique_ptr<std::array<TextureColor, 256>>> ichorDecalPalettes;
	auto found = ichorDecalPalettes.find(texinfo.Texture);
	if (found == ichorDecalPalettes.end()) {
		if (ichorDecalPalettes.size() >= 64) return;
		auto pal = std::make_unique<std::array<TextureColor, 256>>();
		for (int i = 0; i < 256; ++i) {
			auto src = texinfo.Palette[i];
			// Modulated decals use 128 gray as transparent; turn red blood into thick pitch-black ichor.
			float density = std::clamp((128.f - std::min(src.G, src.B)) / 128.f, 0.f, 1.f);
			density *= std::clamp((int(src.R) - std::min(src.G, src.B)) / 10.f, 0.f, 1.f);
			float thick = std::pow(density, .72f);
			float v = 128.f * (1.f - thick * .94f);
			(*pal)[i] = TextureColor(uint8_t(std::lround(v * .92f)), uint8_t(std::lround(v * .96f)), uint8_t(std::lround(v)), src.A);
		}
		found = ichorDecalPalettes.emplace(texinfo.Texture, std::move(pal)).first;
	}
	texinfo.CacheID = uint64_t(uintptr_t(found->second.get()));
	texinfo.Palette = found->second->data();
}
}

void VisibleDecal::DrawDecals(VisibleFrame* frame, BspNode* node)
{
	for (auto& leveldecal : node->Decals)
	{
		if (leveldecal.Decal->Texture())
		{
			engine->render->UpdateTexture(leveldecal.Decal->Texture());

			UTexture* texture = leveldecal.Decal->Texture()->GetAnimTexture();
			engine->render->UpdateTexture(texture);

			// Rune places opaque/masked artwork with WorldDecal as well as
			// modulated blood/shadows. Treating every decal as modulation
			// turns transparent palette borders into black rectangles.
			uint32_t flags = PF_Modulated;
			if (engine->LaunchInfo.IsRune())
			{
				flags = texture->PolyFlags();
				switch (leveldecal.Decal->Style())
				{
				case STY_Normal: break;
				case STY_Masked: flags |= PF_Masked; break;
				case STY_Translucent: flags |= PF_Translucent; break;
				default: flags |= PF_Modulated; break;
				}
				if (leveldecal.Decal->bNoSmooth()) flags |= PF_NoSmooth;
				if (flags & PF_Invisible) continue;
			}

			TextureInfo texinfo;
			texinfo.CacheID = (uint64_t)(ptrdiff_t)texture;
			texinfo.Texture = texture;
			texinfo.Format = texinfo.Texture->UsedFormat;
			texinfo.Mips = texinfo.Texture->UsedMipmaps.data();
			texinfo.NumMips = (int)texinfo.Texture->UsedMipmaps.size();
			texinfo.USize = texinfo.Texture->USize();
			texinfo.VSize = texinfo.Texture->VSize();
			if (texinfo.Texture->Palette())
				texinfo.Palette = (TextureColor*)texinfo.Texture->Palette()->Colors.data();
			if (engine->LaunchInfo.IsRune() && IsBloodDecal(leveldecal.Decal) && IsUndeadDecal(leveldecal.Decal))
				ApplyIchorDecalPalette(texinfo, flags);

			vec3 depthOffset = -frame->ViewRotation.XAxis;

			int count = (int)leveldecal.Positions.size();
			GouraudVertex* points = engine->render->GetTempGouraudVertexBuffer(count);
			for (int i = 0; i < count; i++)
			{
				points[i] = GouraudVertex{};
				points[i].Fog = vec4(0.0f);
				points[i].Light = vec3(1.0f);
				points[i].Point = leveldecal.Positions[i] + depthOffset;
				points[i].UV = leveldecal.UVs[i];
			}

			frame->Device->DrawGouraudPolygon(&frame->Frame, texinfo, points, count, flags);
		}
	}
}

