// tvOS / iOS resource loader. Applications normally replace it (Open Rune serves its fonts from
// SurrealEngine.pk3); this default reads plain files and finds the system UI font with CoreText.
#include "surrealwidgets/core/resourcedata.h"
#include <CoreFoundation/CoreFoundation.h>
#include <CoreText/CoreText.h>
#include <fstream>
#include <stdexcept>

namespace
{
std::vector<uint8_t> ReadBytes(const std::string& filename)
{
	std::ifstream file(filename, std::ios::binary | std::ios::ate);
	if (!file) throw std::runtime_error("Could not open: " + filename);
	auto size = file.tellg();
	if (size < 0) throw std::runtime_error("Could not read size: " + filename);
	std::vector<uint8_t> bytes((size_t)size);
	file.seekg(0);
	if (!file.read(reinterpret_cast<char*>(bytes.data()), size)) throw std::runtime_error("Could not read: " + filename);
	return bytes;
}

std::string FontPath(CTFontUIFontType type)
{
	std::string result;
	CTFontRef font = CTFontCreateUIFontForLanguage(type, 13.0, nullptr);
	if (!font) return result;
	if (auto url = (CFURLRef)CTFontCopyAttribute(font, kCTFontURLAttribute))
	{
		char path[1024];
		if (CFURLGetFileSystemRepresentation(url, true, reinterpret_cast<UInt8*>(path), sizeof(path)))
			result = path;
		CFRelease(url);
	}
	CFRelease(font);
	return result;
}

std::vector<SingleFontData> LoadUIFont(CTFontUIFontType type)
{
	auto path = FontPath(type);
	if (path.empty()) throw std::runtime_error("System font file not found");
	return { SingleFontData{ ReadBytes(path), "" } };
}

class AppleMobileResourceLoader : public ResourceLoader
{
	std::vector<SingleFontData> LoadFont(const std::string& name) override
	{
		if (name == "system") return ResourceData::LoadSystemFont();
		if (name == "monospace") return ResourceData::LoadMonospaceSystemFont();
		return { SingleFontData{ ReadBytes(name + ".ttf"), "" } };
	}
	std::vector<uint8_t> ReadAllBytes(const std::string& filename) override { return ReadBytes(filename); }
};

std::unique_ptr<ResourceLoader>& Loader()
{
	static std::unique_ptr<ResourceLoader> loader = std::make_unique<AppleMobileResourceLoader>();
	return loader;
}
}

std::vector<SingleFontData> ResourceData::LoadSystemFont() { return LoadUIFont(kCTFontUIFontSystem); }
std::vector<SingleFontData> ResourceData::LoadMonospaceSystemFont() { return LoadUIFont(kCTFontUIFontUserFixedPitch); }
double ResourceData::GetSystemFontSize() { return 13.0; }
ResourceLoader* ResourceLoader::Get() { return Loader().get(); }
void ResourceLoader::Set(std::unique_ptr<ResourceLoader> loader) { Loader() = std::move(loader); }
