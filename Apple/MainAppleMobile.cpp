// Open Rune entry point for tvOS / iOS (personal builds).
//
// The original game files are packaged inside the app bundle under game/. The bundle is
// read-only, but the engine writes SE-*.ini files into System/ and saves next to it, so each
// launch prepares a writable game folder in SDL's preference path (Library/Caches on tvOS):
//   - System/ is copied (existing files are kept, preserving the player's settings);
//   - every other top-level folder (Maps, Textures, Sounds, ...) is cloned with APFS
//     clonefile(), which shares the bundle's blocks and costs no extra space. Devices refuse
//     symlinks out of the data container, so links are not an option.
//   - on later launches files added by a newer build (e.g. language packs) are cloned in too.
// tvOS may purge Caches when storage is low; the next launch clones again, but saves and
// settings are lost.

#include "Precomp.h"
#include "GameApp.h"
#include "Utils/File.h"
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_filesystem.h>
#include <SDL2/SDL_hints.h>
#include <SDL2/SDL_stdinc.h>
#include <sys/clonefile.h>
#include <TargetConditionals.h>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <system_error>

namespace fs = std::filesystem;

void OpenRuneAppleShowLoader(); // AppleLoader.mm; hidden by the engine's first frame

namespace
{
	fs::path SdlPath(char* raw, const char* what)
	{
		if (!raw)
			throw std::runtime_error(std::string("SDL could not provide the ") + what + ": " + SDL_GetError());
		fs::path result(raw);
		SDL_free(raw);
		return result;
	}

	// Adds files that exist in the bundle but not yet in the writable copy (for example language
	// files added by a later build); existing files are kept. APFS clones cost no space.
	void CopyMissing(const fs::path& from, const fs::path& to)
	{
		fs::create_directories(to);
		for (const auto& entry : fs::recursive_directory_iterator(from))
		{
			const auto target = to / fs::relative(entry.path(), from);
			if (entry.is_directory())
				fs::create_directories(target);
			else if (!fs::exists(target) && clonefile(entry.path().c_str(), target.c_str(), 0) != 0)
				fs::copy_file(entry.path(), target);
		}
	}

	int RunGame(Array<std::string> args)
	{
		GameApp app;
		return app.main(std::move(args));
	}

	fs::path PrepareGameFolder(const fs::path& bundled, const fs::path& writable)
	{
		if (!fs::is_directory(bundled / "System"))
			throw std::runtime_error("The app contains no Rune game files. Copy your game folders into Apple/GameData (or set OPENRUNE_GAME_DIR) and rebuild; see Apple/README.md.");

		fs::create_directories(writable);
		for (const auto& entry : fs::directory_iterator(bundled))
		{
			const auto name = entry.path().filename();
			const auto target = writable / name;
			if (name == "System")
			{
				CopyMissing(entry.path(), target);
				continue;
			}
			std::error_code ec;
			if (fs::is_symlink(fs::symlink_status(target, ec)))
				fs::remove(target); // left by earlier simulator builds
			else if (fs::exists(target, ec))
			{
				// Already cloned (or created by the engine, like Save/): add what a newer build
				// brought, such as Russian .rut_uax sound packages.
				if (entry.is_directory() && fs::is_directory(target, ec))
					CopyMissing(entry.path(), target);
				continue;
			}

			// Clone under a temporary name and rename, so an interrupted first launch never
			// leaves a half-filled folder that looks complete.
			const auto partial = writable / (name.string() + ".partial");
			fs::remove_all(partial, ec);
			if (clonefile(entry.path().c_str(), partial.c_str(), 0) != 0)
			{
				fs::remove_all(partial, ec);
				if (entry.is_directory())
					fs::copy(entry.path(), partial, fs::copy_options::recursive);
				else
					fs::copy_file(entry.path(), partial);
			}
			fs::rename(partial, target);
		}
		return writable;
	}
}

// Included last: SDL_main.h renames 'main' to SDL_main, which SDL2main's UIKit launcher calls.
#include <SDL2/SDL_main.h>

int main(int argc, char* argv[])
{
	try
	{
		// Keep the screen awake during play.
		SDL_SetHint(SDL_HINT_IDLE_TIMER_DISABLED, "1");
		// The Siri Remote stays a keyboard: arrows, Select = Return, Menu = Escape. Opened as an
		// SDL joystick it would stop producing those keys, and the gamepad poller only follows one
		// controller, so a connected gamepad would silence the remote completely.
		SDL_SetHint(SDL_HINT_TV_REMOTE_AS_JOYSTICK, "0");
#if !TARGET_OS_TV
		// Landscape only. Without this SDL's view controller offers portrait, and an iPad then lays
		// the game view out 820x1180 inside a 1180x820 landscape window (shifted, cropped picture).
		SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
		// Defer the Home-indicator swipe: otherwise iOS holds back and often cancels touches near
		// the bottom edge, where the menus' Back buttons are.
		SDL_SetHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, "2");
#endif
#if TARGET_OS_TV
		// The Siri Remote touchpad reports touches; SDL would turn them into an invisible mouse
		// that hovers and clicks menu items independently of the remote's arrow/select focus.
		// Swipes and presses still arrive as arrow keys and Return.
		SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
#endif

		OpenRuneAppleShowLoader();

		const fs::path bundle = SdlPath(SDL_GetBasePath(), "app bundle path");
		const fs::path storage = SdlPath(SDL_GetPrefPath("OpenRune", "OpenRune"), "writable storage path");
		const fs::path game = PrepareGameFolder(bundle / "game", storage / "game");

		const fs::path config = storage / "config";
		Directory::create((config / "SurrealEngine").string());
		setenv("SURREALENGINE_CONFIG_DIR", config.c_str(), 1);
		setenv("SURREALENGINE_RESOURCE_DIR", bundle.c_str(), 1); // SurrealEngine.pk3
		setenv("SURREALWIDGETS_DISPLAY_BACKEND", "SDL2", 1);
		// Both SDL (surface) and volk (dispatch) load MoltenVK from this exact image.
		setenv("SDL_VULKAN_LIBRARY", (bundle / "Frameworks/MoltenVK.framework/MoltenVK").c_str(), 1);

		Array<std::string> args;
		args.push_back("--direct");
		for (int i = 1; i < argc; i++)
			args.push_back(argv[i]);
		args.push_back(game.string());

		return RunGame(std::move(args));
	}
	catch (const std::exception& e)
	{
		std::cerr << "APPLE_LAUNCH_FAILED: " << e.what() << '\n';
		return 1;
	}
}
