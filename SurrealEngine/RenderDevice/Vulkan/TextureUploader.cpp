
#include "Precomp.h"
#include "TextureUploader.h"
#include "Packages/Engine/Resources/Textures/UTexture.h"
#include "RenderDevice/RenderDevice.h"

#ifdef USE_SSE2
#include <immintrin.h>
#endif

bool TextureUploader::DecodeBC = false;
bool TextureUploader::TranscodeBCtoETC2 = false;

TextureUploader* TextureUploader::GetUploader(TextureFormat format)
{
	if (DecodeBC)
	{
		if (TranscodeBCtoETC2)
		{
			static TextureUploader_BCtoETC2 etc1(1), etc2(2), etc3(3);
			if (format == TextureFormat::BC1 || format == TextureFormat::BC1_PA) return &etc1;
			if (format == TextureFormat::BC2) return &etc2;
			if (format == TextureFormat::BC3) return &etc3;
		}
		static TextureUploader_DecodeBC bc1(1), bc2(2), bc3(3);
		if (format == TextureFormat::BC1 || format == TextureFormat::BC1_PA) return &bc1;
		if (format == TextureFormat::BC2) return &bc2;
		if (format == TextureFormat::BC3) return &bc3;
	}

	static std::map<TextureFormat, std::unique_ptr<TextureUploader>> Uploaders;
	if (Uploaders.empty())
	{
		// Original.
		Uploaders[TextureFormat::P8].reset(new TextureUploader_P8());
		Uploaders[TextureFormat::BGRA8_LM].reset(new TextureUploader_BGRA8_LM());
		Uploaders[TextureFormat::R5G6B5].reset(new TextureUploader_Simple(VK_FORMAT_R5G6B5_UNORM_PACK16, 2));
		// Note: according to formats this should have been VK_FORMAT_BC1_RGB_UNORM_BLOCK, but some textures does use the alpha bit!
		Uploaders[TextureFormat::BC1].reset(new TextureUploader_4x4Block(VK_FORMAT_BC1_RGBA_UNORM_BLOCK, 8));
		Uploaders[TextureFormat::RGB8].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8_UNORM, 3));
		Uploaders[TextureFormat::BGRA8].reset(new TextureUploader_Simple(VK_FORMAT_B8G8R8A8_UNORM, 4));

		// S3TC (continued).
		Uploaders[TextureFormat::BC2].reset(new TextureUploader_4x4Block(VK_FORMAT_BC2_UNORM_BLOCK, 16));
		Uploaders[TextureFormat::BC3].reset(new TextureUploader_4x4Block(VK_FORMAT_BC3_UNORM_BLOCK, 16));

		// RGTC.
		Uploaders[TextureFormat::BC4].reset(new TextureUploader_4x4Block(VK_FORMAT_BC4_UNORM_BLOCK, 8));
		Uploaders[TextureFormat::BC4_S].reset(new TextureUploader_4x4Block(VK_FORMAT_BC4_SNORM_BLOCK, 8));
		Uploaders[TextureFormat::BC5].reset(new TextureUploader_4x4Block(VK_FORMAT_BC5_UNORM_BLOCK, 16));
		Uploaders[TextureFormat::BC5_S].reset(new TextureUploader_4x4Block(VK_FORMAT_BC5_SNORM_BLOCK, 16));

		// BPTC.
		Uploaders[TextureFormat::BC7].reset(new TextureUploader_4x4Block(VK_FORMAT_BC7_UNORM_BLOCK, 16));
		Uploaders[TextureFormat::BC6H_S].reset(new TextureUploader_4x4Block(VK_FORMAT_BC6H_SFLOAT_BLOCK, 16));
		Uploaders[TextureFormat::BC6H].reset(new TextureUploader_4x4Block(VK_FORMAT_BC6H_UFLOAT_BLOCK, 16));

		// Normalized RGBA.
		Uploaders[TextureFormat::RGBA16].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16A16_UNORM, 8));
		Uploaders[TextureFormat::RGBA16_S].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16A16_SNORM, 8));
		//Uploaders[TextureFormat::RGBA32].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32A32_UNORM, 16));
		//Uploaders[TextureFormat::RGBA32_S].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32A32_SNORM, 16));

		// S3TC (continued).
		Uploaders[TextureFormat::BC1_PA].reset(new TextureUploader_4x4Block(VK_FORMAT_BC1_RGBA_UNORM_BLOCK, 8));

		// Normalized RGBA (continued).
		Uploaders[TextureFormat::R8].reset(new TextureUploader_Simple(VK_FORMAT_R8_UNORM, 1));
		Uploaders[TextureFormat::R8_S].reset(new TextureUploader_Simple(VK_FORMAT_R8_SNORM, 1));
		Uploaders[TextureFormat::R16].reset(new TextureUploader_Simple(VK_FORMAT_R16_UNORM, 2));
		Uploaders[TextureFormat::R16_S].reset(new TextureUploader_Simple(VK_FORMAT_R16_SNORM, 2));
		//Uploaders[TextureFormat::R32].reset(new TextureUploader_Simple(VK_FORMAT_R32_UNORM, 4));
		//Uploaders[TextureFormat::R32_S].reset(new TextureUploader_Simple(VK_FORMAT_R32_SNORM, 4));
		Uploaders[TextureFormat::RG8].reset(new TextureUploader_Simple(VK_FORMAT_R8G8_UNORM, 2));
		Uploaders[TextureFormat::RG8_S].reset(new TextureUploader_Simple(VK_FORMAT_R8G8_SNORM, 2));
		Uploaders[TextureFormat::RG16].reset(new TextureUploader_Simple(VK_FORMAT_R16G16_UNORM, 4));
		Uploaders[TextureFormat::RG16_S].reset(new TextureUploader_Simple(VK_FORMAT_R16G16_SNORM, 4));
		//Uploaders[TextureFormat::RG32].reset(new TextureUploader_Simple(VK_FORMAT_R32G32_UNORM, 8));
		//Uploaders[TextureFormat::RG32_S].reset(new TextureUploader_Simple(VK_FORMAT_R32G32_SNORM, 8));
		Uploaders[TextureFormat::RGB8_S].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8_SNORM, 3));
		Uploaders[TextureFormat::RGB16_].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16_UNORM, 6));
		Uploaders[TextureFormat::RGB16_S].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16_SNORM, 6));
		//Uploaders[TextureFormat::RGB32].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32_UNORM, 12));
		//Uploaders[TextureFormat::RGB32_S].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32_SNORM, 12));
		Uploaders[TextureFormat::RGBA8_].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8A8_UNORM, 4));
		Uploaders[TextureFormat::RGBA8_S].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8A8_SNORM, 4));

		// Floating point RGBA.
		Uploaders[TextureFormat::R16_F].reset(new TextureUploader_Simple(VK_FORMAT_R16_SFLOAT, 2));
		Uploaders[TextureFormat::R32_F].reset(new TextureUploader_Simple(VK_FORMAT_R32_SFLOAT, 4));
		Uploaders[TextureFormat::RG16_F].reset(new TextureUploader_Simple(VK_FORMAT_R16G16_SFLOAT, 4));
		Uploaders[TextureFormat::RG32_F].reset(new TextureUploader_Simple(VK_FORMAT_R32G32_SFLOAT, 8));
		Uploaders[TextureFormat::RGB16_F].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16_SFLOAT, 6));
		Uploaders[TextureFormat::RGB32_F].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32_SFLOAT, 12));
		Uploaders[TextureFormat::RGBA16_F].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16A16_SFLOAT, 8));
		Uploaders[TextureFormat::RGBA32_F].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32A32_SFLOAT, 16));

		// ETC1/ETC2/EAC.
		//Uploaders[TextureFormat::ETC1].reset(new TextureUploader_4x4Block(VK_FORMAT_ETC1_R8G8B8_UNORM_BLOCK, 8));
		Uploaders[TextureFormat::ETC2].reset(new TextureUploader_4x4Block(VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK, 8));
		Uploaders[TextureFormat::ETC2_PA].reset(new TextureUploader_4x4Block(VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK, 8));
		Uploaders[TextureFormat::ETC2_RGB_EAC_A].reset(new TextureUploader_4x4Block(VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK, 16));
		Uploaders[TextureFormat::EAC_R].reset(new TextureUploader_4x4Block(VK_FORMAT_EAC_R11_UNORM_BLOCK, 8));
		Uploaders[TextureFormat::EAC_R_S].reset(new TextureUploader_4x4Block(VK_FORMAT_EAC_R11_SNORM_BLOCK, 8));
		Uploaders[TextureFormat::EAC_RG].reset(new TextureUploader_4x4Block(VK_FORMAT_EAC_R11G11_UNORM_BLOCK, 16));
		Uploaders[TextureFormat::EAC_RG_S].reset(new TextureUploader_4x4Block(VK_FORMAT_EAC_R11G11_SNORM_BLOCK, 16));

		// ASTC.
		Uploaders[TextureFormat::ASTC_4x4].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_4x4_UNORM_BLOCK, 4, 4, 16));
		Uploaders[TextureFormat::ASTC_5x4].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_5x4_UNORM_BLOCK, 5, 4, 16));
		Uploaders[TextureFormat::ASTC_5x5].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_5x5_UNORM_BLOCK, 5, 5, 16));
		Uploaders[TextureFormat::ASTC_6x5].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_6x5_UNORM_BLOCK, 6, 5, 16));
		Uploaders[TextureFormat::ASTC_6x6].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_6x6_UNORM_BLOCK, 6, 6, 16));
		Uploaders[TextureFormat::ASTC_8x5].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_8x5_UNORM_BLOCK, 8, 5, 16));
		Uploaders[TextureFormat::ASTC_8x6].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_8x6_UNORM_BLOCK, 8, 6, 16));
		Uploaders[TextureFormat::ASTC_8x8].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_8x8_UNORM_BLOCK, 8, 8, 16));
		Uploaders[TextureFormat::ASTC_10x5].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_10x5_UNORM_BLOCK, 10, 5, 16));
		Uploaders[TextureFormat::ASTC_10x6].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_10x6_UNORM_BLOCK, 10, 6, 16));
		Uploaders[TextureFormat::ASTC_10x8].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_10x8_UNORM_BLOCK, 10, 8, 16));
		Uploaders[TextureFormat::ASTC_10x10].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_10x10_UNORM_BLOCK, 10, 10, 16));
		Uploaders[TextureFormat::ASTC_12x10].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_12x10_UNORM_BLOCK, 12, 10, 16));
		Uploaders[TextureFormat::ASTC_12x12].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_12x12_UNORM_BLOCK, 12, 12, 16));
		//Uploaders[TextureFormat::ASTC_3x3x3].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_3x3x3_UNORM_BLOCK, 3, 3, 3, 16));
		//Uploaders[TextureFormat::ASTC_4x3x3].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_4x3x3_UNORM_BLOCK, 4, 3, 3, 16));
		//Uploaders[TextureFormat::ASTC_4x4x3].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_4x4x3_UNORM_BLOCK, 4, 4, 3, 16));
		//Uploaders[TextureFormat::ASTC_4x4x4].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_4x4x4_UNORM_BLOCK, 4, 4, 4, 16));
		//Uploaders[TextureFormat::ASTC_5x4x4].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_5x4x4_UNORM_BLOCK, 5, 4, 4, 16));
		//Uploaders[TextureFormat::ASTC_5x5x4].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_5x5x4_UNORM_BLOCK, 5, 5, 4, 16));
		//Uploaders[TextureFormat::ASTC_5x5x5].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_5x5x5_UNORM_BLOCK, 5, 5, 5, 16));
		//Uploaders[TextureFormat::ASTC_6x5x5].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_6x5x5_UNORM_BLOCK, 6, 5, 5, 16));
		//Uploaders[TextureFormat::ASTC_6x6x5].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_6x6x5_UNORM_BLOCK, 6, 6, 5, 16));
		//Uploaders[TextureFormat::ASTC_6x6x6].reset(new TextureUploader_3DBlock(VK_FORMAT_ASTC_6x6x6_UNORM_BLOCK, 6, 6, 6, 16));

		// PVRTC.
		// Requires VK_IMG_format_pvrtc
		//Uploaders[VK_FORMAT_PVRTC1_2BPP_UNORM_BLOCK_IMG].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_12x12_UNORM_BLOCK, 8, 4, 8));
		//Uploaders[VK_FORMAT_PVRTC1_4BPP_UNORM_BLOCK_IMG].reset(new TextureUploader_4x4Block(VK_FORMAT_ASTC_12x12_UNORM_BLOCK, 8));
		//Uploaders[VK_FORMAT_PVRTC2_2BPP_UNORM_BLOCK_IMG].reset(new TextureUploader_2DBlock(VK_FORMAT_ASTC_12x12_UNORM_BLOCK, 8, 4, 8));
		//Uploaders[VK_FORMAT_PVRTC2_4BPP_UNORM_BLOCK_IMG].reset(new TextureUploader_4x4Block(VK_FORMAT_ASTC_12x12_UNORM_BLOCK, 8));

		// RGBA (Integral).
		Uploaders[TextureFormat::R8_UI].reset(new TextureUploader_Simple(VK_FORMAT_R8_UINT, 1));
		Uploaders[TextureFormat::R8_I].reset(new TextureUploader_Simple(VK_FORMAT_R8_SINT, 1));
		Uploaders[TextureFormat::R16_UI].reset(new TextureUploader_Simple(VK_FORMAT_R16_UINT, 2));
		Uploaders[TextureFormat::R16_I].reset(new TextureUploader_Simple(VK_FORMAT_R16_SINT, 2));
		Uploaders[TextureFormat::R32_UI].reset(new TextureUploader_Simple(VK_FORMAT_R32_UINT, 4));
		Uploaders[TextureFormat::R32_I].reset(new TextureUploader_Simple(VK_FORMAT_R32_SINT, 4));
		Uploaders[TextureFormat::RG8_UI].reset(new TextureUploader_Simple(VK_FORMAT_R8G8_UINT, 2));
		Uploaders[TextureFormat::RG8_I].reset(new TextureUploader_Simple(VK_FORMAT_R8G8_SINT, 2));
		Uploaders[TextureFormat::RG16_UI].reset(new TextureUploader_Simple(VK_FORMAT_R16G16_UINT, 4));
		Uploaders[TextureFormat::RG16_I].reset(new TextureUploader_Simple(VK_FORMAT_R16G16_SINT, 4));
		Uploaders[TextureFormat::RG32_UI].reset(new TextureUploader_Simple(VK_FORMAT_R32G32_UINT, 8));
		Uploaders[TextureFormat::RG32_I].reset(new TextureUploader_Simple(VK_FORMAT_R32G32_SINT, 8));
		Uploaders[TextureFormat::RGB8_UI].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8_UINT, 3));
		Uploaders[TextureFormat::RGB8_I].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8_SINT, 3));
		Uploaders[TextureFormat::RGB16_UI].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16_UINT, 6));
		Uploaders[TextureFormat::RGB16_I].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16_SINT, 6));
		Uploaders[TextureFormat::RGB32_UI].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32_UINT, 12));
		Uploaders[TextureFormat::RGB32_I].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32_SINT, 12));
		Uploaders[TextureFormat::RGBA8_UI].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8A8_UINT, 4));
		Uploaders[TextureFormat::RGBA8_I].reset(new TextureUploader_Simple(VK_FORMAT_R8G8B8A8_SINT, 4));
		Uploaders[TextureFormat::RGBA16_UI].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16A16_UINT, 8));
		Uploaders[TextureFormat::RGBA16_I].reset(new TextureUploader_Simple(VK_FORMAT_R16G16B16A16_SINT, 8));
		Uploaders[TextureFormat::RGBA32_UI].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32A32_UINT, 16));
		Uploaders[TextureFormat::RGBA32_I].reset(new TextureUploader_Simple(VK_FORMAT_R32G32B32A32_SINT, 16));

		// Special.
		//Uploaders[TextureFormat::ARGB8].reset(new TextureUploader_ARGB8());
		//Uploaders[TextureFormat::ABGR8].reset(new TextureUploader_ABGR8());
		Uploaders[TextureFormat::RGB10A2].reset(new TextureUploader_RGB10A2());
		Uploaders[TextureFormat::RGB10A2_UI].reset(new TextureUploader_RGB10A2_UI());
		Uploaders[TextureFormat::RGB10A2_LM].reset(new TextureUploader_RGB10A2_LM());
		//Uploaders[TextureFormat::RGB9E5].reset(new TextureUploader_RGB9E5());
		//Uploaders[TextureFormat::P8_RGB9E5].reset(new TextureUploader_P8_RGB9E5());
		//Uploaders[TextureFormat::R1].reset(new TextureUploader_R1());
		//Uploaders[TextureFormat::RGB10A2_S].reset(new TextureUploader_RGB10A2_S());
		//Uploaders[TextureFormat::RGB10A2_I].reset(new TextureUploader_RGB10A2_I());
		//Uploaders[TextureFormat::R11G11B10_F].reset(new TextureUploader_R11G11B10_F());

		// Normalized BGR.
		//Uploaders[TextureFormat::B5G6R5].reset(new TextureUploader_B5G6R5());
		//Uploaders[TextureFormat::BGR8].reset(new TextureUploader_BGR8());

		// Double precission floating point RGBA.
		//Uploaders[TextureFormat::R64_F].reset(new TextureUploader_R64_F());
		//Uploaders[TextureFormat::RG64_F].reset(new TextureUploader_RG64_F());
		//Uploaders[TextureFormat::RGB64_F].reset(new TextureUploader_RGB64_F());
		//Uploaders[TextureFormat::RGBA64_F].reset(new TextureUploader_RGBA64_F());
	}

	auto it = Uploaders.find(format);
	if (it != Uploaders.end())
		return it->second.get();
	else
		return nullptr;
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_P8::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * 4;
}

void TextureUploader_P8::UploadRect(void* d, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int pitch = mip->Width;
	uint8_t* src = mip->Data.data() + x + y * pitch;
	TextureColor* Ptr = (TextureColor*)d;
	if (masked)
	{
		TextureColor translucent(0, 0, 0, 0);
		for (int i = 0; i < h; i++)
		{
			for (int j = 0; j < w; j++)
			{
				int idx = src[j];
				*Ptr++ = (idx != 0) ? palette[idx] : translucent;
			}
			src += pitch;
		}
	}
	else
	{
		for (int i = 0; i < h; i++)
		{
			for (int j = 0; j < w; j++)
			{
				int idx = src[j];
				*Ptr++ = palette[idx];
			}
			src += pitch;
		}
	}
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_BGRA8_LM::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * 4;
}

void TextureUploader_BGRA8_LM::UploadRect(void* dst, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
#ifdef USE_SSE2
	int pitch = mip->Width;
	TextureColor* src = ((TextureColor*)mip->Data.data()) + x + y * pitch;
	auto Ptr = (TextureColor*)dst;
	if (w % 4 == 0)
	{
		for (int i = 0; i < h; i++)
		{
			for (int j = 0; j < w; j += 4)
			{
				__m128i p = _mm_loadu_si128((const __m128i*)(src + j));
				__m128i p_hi = _mm_unpackhi_epi8(p, _mm_setzero_si128());
				__m128i p_lo = _mm_unpacklo_epi8(p, _mm_setzero_si128());
				p_hi = _mm_shufflehi_epi16(p_hi, _MM_SHUFFLE(3, 0, 1, 2));
				p_hi = _mm_shufflelo_epi16(p_hi, _MM_SHUFFLE(3, 0, 1, 2));
				p_hi = _mm_slli_epi16(p_hi, 1);
				p_lo = _mm_shufflehi_epi16(p_lo, _MM_SHUFFLE(3, 0, 1, 2));
				p_lo = _mm_shufflelo_epi16(p_lo, _MM_SHUFFLE(3, 0, 1, 2));
				p_lo = _mm_slli_epi16(p_lo, 1);
				p = _mm_packus_epi16(p_lo, p_hi);
				_mm_storeu_si128((__m128i*)(Ptr + j), p);
			}
			Ptr += w;
			src += pitch;
		}
	}
	else
	{
		for (int i = 0; i < h; i++)
		{
			for (int j = 0; j < w; j++)
			{
				TextureColor Src = src[j];
				Ptr->R = Src.B << 1;
				Ptr->G = Src.G << 1;
				Ptr->B = Src.R << 1;
				Ptr->A = Src.A << 1;
				Ptr++;
			}
			src += pitch;
		}
	}
#else
	int pitch = mip->Width;
	TextureColor* src = ((TextureColor*)mip->Data.data()) + x + y * pitch;
	auto Ptr = (TextureColor*)dst;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			TextureColor Src = src[j];
			Ptr->R = Src.B << 1;
			Ptr->G = Src.G << 1;
			Ptr->B = Src.R << 1;
			Ptr->A = Src.A << 1;
			Ptr++;
		}
		src += pitch;
	}
#endif
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_RGB10A2::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * 8;
}

void TextureUploader_RGB10A2::UploadRect(void* dst, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int pitch = mip->Width;
	uint32_t* src = ((uint32_t*)mip->Data.data()) + x + y * pitch;
	uint16_t* Ptr = (uint16_t*)dst;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			uint32_t c = *Ptr;
			uint32_t r = (c >> 22) & 0x3ff;
			uint32_t g = (c >> 12) & 0x3ff;
			uint32_t b = (c >> 2) & 0x3ff;
			uint32_t a = c & 0x3;

			r = r * 0xffff / 0x3ff;
			g = g * 0xffff / 0x3ff;
			b = b * 0xffff / 0x3ff;
			a = a * 0xffff / 0x3;

			*(Ptr++) = r;
			*(Ptr++) = g;
			*(Ptr++) = b;
			*(Ptr++) = a;
		}
		src += pitch;
	}
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_RGB10A2_UI::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * 8;
}

void TextureUploader_RGB10A2_UI::UploadRect(void* dst, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int pitch = mip->Width;
	uint32_t* src = ((uint32_t*)mip->Data.data()) + x + y * pitch;
	uint16_t* Ptr = (uint16_t*)dst;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			uint32_t c = *Ptr;
			uint32_t r = (c >> 22) & 0x3ff;
			uint32_t g = (c >> 12) & 0x3ff;
			uint32_t b = (c >> 2) & 0x3ff;
			uint32_t a = c & 0x3;

			*(Ptr++) = r;
			*(Ptr++) = g;
			*(Ptr++) = b;
			*(Ptr++) = a;
		}
		src += pitch;
	}
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_RGB10A2_LM::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * 8;
}

void TextureUploader_RGB10A2_LM::UploadRect(void* dst, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int pitch = mip->Width;
	uint32_t* src = ((uint32_t*)mip->Data.data()) + x + y * pitch;
	uint16_t* Ptr = (uint16_t*)dst;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			uint32_t c = *Ptr;
			uint32_t r = (c >> 22) & 0x3ff;
			uint32_t g = (c >> 12) & 0x3ff;
			uint32_t b = (c >> 2) & 0x3ff;
			uint32_t a = c & 0x3;

			r = (r << 1) * 0xffff / 0xff;
			g = (g << 1) * 0xffff / 0xff;
			b = (b << 1) * 0xffff / 0xff;
			a = (a << 1) * 0xffff / 0x3;

			*(Ptr++) = r;
			*(Ptr++) = g;
			*(Ptr++) = b;
			*(Ptr++) = a;
		}
		src += pitch;
	}
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_Simple::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * BytesPerPixel;
}

void TextureUploader_Simple::UploadRect(void* d, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int pitch = mip->Width * BytesPerPixel;
	int size = w * BytesPerPixel;
	uint8_t* src = mip->Data.data() + x * BytesPerPixel + y * pitch;
	uint8_t* dst = (uint8_t*)d;
	for (int i = 0; i < h; i++)
	{
		memcpy(dst, src, size);
		dst += size;
		src += pitch;
	}
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_4x4Block::GetUploadSize(int x, int y, int w, int h)
{
	int x0 = x / 4;
	int y0 = y / 4;
	int x1 = (x + w + 3) / 4;
	int y1 = (y + h + 3) / 4;
	return (x1 - x0) * (y1 - y0) * BytesPerBlock;
}

void TextureUploader_4x4Block::UploadRect(void* d, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int x0 = x / 4;
	int y0 = y / 4;
	int x1 = (x + w + 3) / 4;
	int y1 = (y + h + 3) / 4;

	int pitch = (mip->Width + 3) / 4 * BytesPerBlock;
	int size = (x1 - x0) * BytesPerBlock;
	uint8_t* src = mip->Data.data() + x0 * BytesPerBlock + y0 * pitch;
	uint8_t* dst = (uint8_t*)d;
	for (int i = y0; i < y1; i++)
	{
		memcpy(dst, src, size);
		dst += size;
		src += pitch;
	}
}

/////////////////////////////////////////////////////////////////////////////

static void DecodeBCColor(const uint8_t* b, bool allowPunchThrough, uint8_t rgba[64])
{
	const uint16_t c0 = uint16_t(b[0] | (b[1] << 8)), c1 = uint16_t(b[2] | (b[3] << 8));
	uint8_t p[4][4];
	auto expand = [](uint16_t c, uint8_t* out) {
		// Bit replication, as GPUs expand 5:6:5.
		const int r = (c >> 11) & 31, g = (c >> 5) & 63, bl = c & 31;
		out[0] = uint8_t((r << 3) | (r >> 2));
		out[1] = uint8_t((g << 2) | (g >> 4));
		out[2] = uint8_t((bl << 3) | (bl >> 2));
		out[3] = 255;
	};
	expand(c0, p[0]);
	expand(c1, p[1]);
	if (c0 > c1 || !allowPunchThrough)
	{
		for (int i = 0; i < 3; i++)
		{
			p[2][i] = uint8_t((2 * p[0][i] + p[1][i]) / 3);
			p[3][i] = uint8_t((p[0][i] + 2 * p[1][i]) / 3);
		}
		p[2][3] = p[3][3] = 255;
	}
	else
	{
		for (int i = 0; i < 3; i++)
			p[2][i] = uint8_t((p[0][i] + p[1][i]) / 2);
		p[2][3] = 255;
		p[3][0] = p[3][1] = p[3][2] = p[3][3] = 0; // BC1 transparent black
	}
	const uint32_t bits = uint32_t(b[4]) | (uint32_t(b[5]) << 8) | (uint32_t(b[6]) << 16) | (uint32_t(b[7]) << 24);
	for (int t = 0; t < 16; t++)
		memcpy(rgba + t * 4, p[(bits >> (t * 2)) & 3], 4);
}

void TextureUploader_DecodeBC::DecodeBlock(int bcVersion, const uint8_t* block, uint8_t rgba[64])
{
	if (bcVersion == 1)
	{
		DecodeBCColor(block, true, rgba);
		return;
	}
	// BC2/BC3: 8 bytes of alpha, then a color block that is always 4-color.
	DecodeBCColor(block + 8, false, rgba);
	if (bcVersion == 2)
	{
		for (int t = 0; t < 16; t++)
		{
			int nibble = (block[t / 2] >> ((t & 1) * 4)) & 15;
			rgba[t * 4 + 3] = uint8_t(nibble * 17);
		}
		return;
	}
	const int a0 = block[0], a1 = block[1];
	int a[8] = { a0, a1 };
	if (a0 > a1)
	{
		for (int i = 1; i < 7; i++) a[i + 1] = ((7 - i) * a0 + i * a1) / 7;
	}
	else
	{
		for (int i = 1; i < 5; i++) a[i + 1] = ((5 - i) * a0 + i * a1) / 5;
		a[6] = 0;
		a[7] = 255;
	}
	uint64_t bits = 0;
	for (int i = 0; i < 6; i++) bits |= uint64_t(block[2 + i]) << (8 * i);
	for (int t = 0; t < 16; t++)
		rgba[t * 4 + 3] = uint8_t(a[(bits >> (t * 3)) & 7]);
}

int TextureUploader_DecodeBC::GetUploadSize(int x, int y, int w, int h)
{
	return w * h * 4;
}

void TextureUploader_DecodeBC::UploadRect(void* d, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	const int bytesPerBlock = Version == 1 ? 8 : 16;
	const int blocksPerRow = (mip->Width + 3) / 4;
	const size_t available = mip->Data.size();
	uint8_t* dst = (uint8_t*)d;
	uint8_t texels[64];
	for (int by = y / 4; by <= (y + h - 1) / 4; by++)
	{
		for (int bx = x / 4; bx <= (x + w - 1) / 4; bx++)
		{
			const size_t offset = (size_t(by) * blocksPerRow + bx) * bytesPerBlock;
			if (offset + bytesPerBlock <= available)
				DecodeBlock(Version, mip->Data.data() + offset, texels);
			else
				memset(texels, 0, sizeof(texels)); // Truncated data: transparent instead of reading past the end.
			for (int ty = 0; ty < 4; ty++)
			{
				const int py = by * 4 + ty;
				if (py < y || py >= y + h) continue;
				for (int tx = 0; tx < 4; tx++)
				{
					const int px = bx * 4 + tx;
					if (px < x || px >= x + w) continue;
					memcpy(dst + (size_t(py - y) * w + (px - x)) * 4, texels + (ty * 4 + tx) * 4, 4);
				}
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////

namespace
{
	inline int Clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

	void EncodeEACAlphaBlock(const uint8_t rgba[64], uint8_t out[8])
	{
		int minA = 255, maxA = 0;
		for (int i = 0; i < 16; i++)
		{
			int a = rgba[i * 4 + 3];
			if (a < minA) minA = a;
			if (a > maxA) maxA = a;
		}
		if (minA == maxA)
		{
			out[0] = uint8_t(minA);
			memset(out + 1, 0, 7);
			return;
		}
		// Khronos EAC alpha modifier table 0 covers [-15..+14], spanning full 0..255 with multiplier <= 9.
		static const int kTable0[8] = { -3, -6, -9, -15, 2, 5, 8, 14 };
		const int base = (minA + maxA + 1) / 2;
		const int halfRange = std::max(maxA - base, base - minA);
		int mult = (halfRange + 13) / 14;
		if (mult < 1) mult = 1;
		if (mult > 15) mult = 15;

		uint64_t word = (uint64_t(uint8_t(base)) << 56) | (uint64_t(mult) << 52); // tableIndex = 0
		// ETC2/EAC pixel order is column-major: index = x * 4 + y.
		for (int x = 0; x < 4; x++)
		{
			for (int y = 0; y < 4; y++)
			{
				const int a = rgba[(y * 4 + x) * 4 + 3];
				int bestIdx = 0;
				int bestErr = 1 << 30;
				for (int idx = 0; idx < 8; idx++)
				{
					int pred = Clamp255(base + kTable0[idx] * mult);
					int err = a - pred;
					err *= err;
					if (err < bestErr) { bestErr = err; bestIdx = idx; }
				}
				const int bitPos = 45 - (x * 4 + y) * 3;
				word |= uint64_t(bestIdx) << bitPos;
			}
		}
		for (int i = 0; i < 8; i++)
			out[i] = uint8_t((word >> (56 - i * 8)) & 0xFF);
	}

	void EncodeETC1RGBBlock(const uint8_t rgba[64], uint8_t out[8])
	{
		static const int kModTables[8][4] = {
			{  2,   8,  -2,   -8 },
			{  5,  17,  -5,  -17 },
			{  9,  29,  -9,  -29 },
			{ 13,  42, -13,  -42 },
			{ 18,  60, -18,  -60 },
			{ 24,  80, -24,  -80 },
			{ 33, 106, -33, -106 },
			{ 47, 183, -47, -183 }
		};

		int bestTotalErr = 1 << 30;
		uint8_t bestBytes[8] = {};

		for (int flip = 0; flip < 2; flip++)
		{
			int base4[2][3];
			int bestTable[2] = { 0, 0 };
			uint16_t msb = 0, lsb = 0;
			int flipErr = 0;

			for (int sub = 0; sub < 2; sub++)
			{
				int sumR = 0, sumG = 0, sumB = 0;
				for (int i = 0; i < 8; i++)
				{
					int x = flip ? (i & 3) : (sub * 2 + (i >> 2));
					int y = flip ? (sub * 2 + (i >> 2)) : (i & 3);
					const uint8_t* p = rgba + (y * 4 + x) * 4;
					sumR += p[0]; sumG += p[1]; sumB += p[2];
				}
				int r4 = ((sumR / 8) * 15 + 127) / 255;
				int g4 = ((sumG / 8) * 15 + 127) / 255;
				int b4 = ((sumB / 8) * 15 + 127) / 255;
				base4[sub][0] = r4; base4[sub][1] = g4; base4[sub][2] = b4;
				int r8 = (r4 << 4) | r4, g8 = (g4 << 4) | g4, b8 = (b4 << 4) | b4;

				int subBestErr = 1 << 30;
				uint16_t subMsb = 0, subLsb = 0;
				for (int t = 0; t < 8; t++)
				{
					int cand[4][3];
					for (int m = 0; m < 4; m++)
					{
						int d = kModTables[t][m];
						cand[m][0] = Clamp255(r8 + d);
						cand[m][1] = Clamp255(g8 + d);
						cand[m][2] = Clamp255(b8 + d);
					}
					int err = 0;
					uint16_t curMsb = 0, curLsb = 0;
					for (int i = 0; i < 8; i++)
					{
						int x = flip ? (i & 3) : (sub * 2 + (i >> 2));
						int y = flip ? (sub * 2 + (i >> 2)) : (i & 3);
						const uint8_t* p = rgba + (y * 4 + x) * 4;
						int pixBest = 1 << 30;
						int bestM = 0;
						for (int m = 0; m < 4; m++)
						{
							int dr = int(p[0]) - cand[m][0];
							int dg = int(p[1]) - cand[m][1];
							int db = int(p[2]) - cand[m][2];
							int e = dr * dr + dg * dg + db * db;
							if (e < pixBest) { pixBest = e; bestM = m; }
						}
						err += pixBest;
						const int k = x * 4 + y;
						if (bestM & 2) curMsb |= uint16_t(1u << k);
						if (bestM & 1) curLsb |= uint16_t(1u << k);
					}
					if (err < subBestErr)
					{
						subBestErr = err;
						bestTable[sub] = t;
						subMsb = curMsb;
						subLsb = curLsb;
					}
				}
				flipErr += subBestErr;
				msb |= subMsb;
				lsb |= subLsb;
			}

			if (flipErr < bestTotalErr)
			{
				bestTotalErr = flipErr;
				bestBytes[0] = uint8_t((base4[0][0] << 4) | base4[1][0]);
				bestBytes[1] = uint8_t((base4[0][1] << 4) | base4[1][1]);
				bestBytes[2] = uint8_t((base4[0][2] << 4) | base4[1][2]);
				bestBytes[3] = uint8_t((bestTable[0] << 5) | (bestTable[1] << 2) | flip);
				bestBytes[4] = uint8_t(msb >> 8);
				bestBytes[5] = uint8_t(msb & 0xFF);
				bestBytes[6] = uint8_t(lsb >> 8);
				bestBytes[7] = uint8_t(lsb & 0xFF);
			}
		}
		memcpy(out, bestBytes, 8);
	}
}

int TextureUploader_BCtoETC2::GetUploadSize(int x, int y, int w, int h)
{
	int x0 = x / 4;
	int y0 = y / 4;
	int x1 = (x + w + 3) / 4;
	int y1 = (y + h + 3) / 4;
	return (x1 - x0) * (y1 - y0) * 16;
}

void TextureUploader_BCtoETC2::UploadRect(void* d, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	const int bytesPerBlock = Version == 1 ? 8 : 16;
	const int blocksPerRow = (mip->Width + 3) / 4;
	const size_t available = mip->Data.size();
	uint8_t* dst = (uint8_t*)d;
	uint8_t texels[64];

	const int bx0 = x / 4;
	const int by0 = y / 4;
	const int bx1 = (x + w + 3) / 4;
	const int by1 = (y + h + 3) / 4;
	for (int by = by0; by < by1; by++)
	{
		for (int bx = bx0; bx < bx1; bx++)
		{
			const size_t offset = (size_t(by) * blocksPerRow + bx) * bytesPerBlock;
			if (offset + bytesPerBlock <= available)
				TextureUploader_DecodeBC::DecodeBlock(Version, mip->Data.data() + offset, texels);
			else
				memset(texels, 0, sizeof(texels));
			EncodeEACAlphaBlock(texels, dst);
			EncodeETC1RGBBlock(texels, dst + 8);
			dst += 16;
		}
	}
}

/////////////////////////////////////////////////////////////////////////////

int TextureUploader_2DBlock::GetUploadSize(int x, int y, int w, int h)
{
	int x0 = x / BlockX;
	int y0 = y / BlockY;
	int x1 = (x + w + BlockX - 1) / BlockX;
	int y1 = (y + h + BlockY - 1) / BlockY;
	return (x1 - x0) * (y1 - y0) * BytesPerBlock;
}

void TextureUploader_2DBlock::UploadRect(void* d, UnrealMipmap* mip, int x, int y, int w, int h, TextureColor* palette, bool masked)
{
	int x0 = x / BlockX;
	int y0 = y / BlockY;
	int x1 = (x + w + BlockX - 1) / BlockX;
	int y1 = (y + h + BlockY - 1) / BlockY;

	int pitch = (mip->Width + BlockX - 1) / BlockX * BytesPerBlock;
	int size = (x1 - x0) * BytesPerBlock;
	uint8_t* src = mip->Data.data() + x0 * BytesPerBlock + y0 * pitch;
	uint8_t* dst = (uint8_t*)d;
	for (int i = y0; i < y1; i++)
	{
		memcpy(dst, src, size);
		dst += size;
		src += pitch;
	}
}
