// UIScene support for the SDL2 backend on tvOS / iOS.
//
// Apps built with the tvOS/iOS 27 SDKs must adopt the UIScene life cycle, but SDL2 still creates
// plain UIWindows without a scene, which UIKit then never shows. Info.plist names
// OpenRuneSceneDelegate as the scene delegate; every SDL window is attached to the connected
// UIWindowScene right after creation.

#import <UIKit/UIKit.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>

@interface OpenRuneSceneDelegate : UIResponder <UIWindowSceneDelegate>
@property (strong, nonatomic) UIWindow* window;     // the SDL game window
@property (strong, nonatomic) UIWindow* safeProbe;  // iOS: invisible, full screen, reports the safe area
@end

static void FitWindowsToScene(UIWindowScene* scene);
static bool FillScreen = false; // Video > Screen area: Full screen ignores the safe area

#if !TARGET_OS_TV
// Full-screen view whose safe-area insets track the notch / Dynamic Island / rounded corners for
// the current orientation; it refits the game window whenever they change.
@interface OpenRuneSafeAreaProbe : UIView
@end
@implementation OpenRuneSafeAreaProbe
- (void)safeAreaInsetsDidChange
{
	[super safeAreaInsetsDidChange];
	if (self.window.windowScene)
		FitWindowsToScene(self.window.windowScene);
}
@end
#endif

// SDL creates its windows with initWithFrame: before the scene has its final orientation (an
// iPad launched in portrait then rotates to the landscape-only game). Such windows keep their
// frame, so SDL never sees a resize and the swapchain stays portrait. Refit every window of the
// scene whenever its size or orientation changes (rotation, iPadOS window resizing).
// On iPhone/iPad the game window is also kept inside the horizontal safe area: the sides with the
// Dynamic Island / notch and rounded corners become black bars, so no part of the picture or the
// HUD hides under them. Other windows (loader, touch controls) stay full screen.
static void FitWindowsToScene(UIWindowScene* scene)
{
	const CGRect bounds = scene.coordinateSpace.bounds;
	OpenRuneSceneDelegate* delegate = [scene.delegate isKindOfClass:OpenRuneSceneDelegate.class] ? (OpenRuneSceneDelegate*)scene.delegate : nil;
	CGRect game = bounds;
#if !TARGET_OS_TV
	if (delegate.safeProbe && !FillScreen)
	{
		const UIEdgeInsets safe = delegate.safeProbe.safeAreaInsets;
		game.origin.x += safe.left;
		game.size.width -= safe.left + safe.right;
	}
#endif
	for (UIWindow* window in scene.windows)
	{
		const CGRect frame = window == delegate.window ? game : bounds;
		const bool moved = !CGRectEqualToRect(window.frame, frame);
		if (window != delegate.window)
		{
			if (moved)
				window.frame = frame;
			continue;
		}
		// A launch in portrait followed by the turn to landscape could apply the size change to SDL's
		// view twice through autoresizing (a 1180x820 window held a 1540x460 view); the game then
		// rendered shrunken and offset and touches missed. Keep the root view exactly on its window.
		UIView* root = window.rootViewController.view;
		const CGRect rootFrame = CGRectMake(0, 0, frame.size.width, frame.size.height);
		if (!moved && (!root || CGRectEqualToRect(root.frame, rootFrame)))
			continue;
		if (moved && !CGRectIsEmpty(window.frame))
		{
			// The engine needs a few frames (~140 ms) to present at the new size; until then the
			// old frame would be shown stretched (MoltenVK owns the layer's scaling). Cover the
			// game with black for that moment and fade it out instead.
			UIView* cover = [[UIView alloc] initWithFrame:window.bounds];
			cover.backgroundColor = UIColor.blackColor;
			cover.userInteractionEnabled = NO;
			cover.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
			[window addSubview:cover];
			dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.25 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
				[UIView animateWithDuration:0.15 animations:^{ cover.alpha = 0; } completion:^(BOOL) { [cover removeFromSuperview]; }];
			});
		}
		window.frame = frame;
		root.frame = rootFrame;
		// SDL caches the window size and only refreshes it from its view controller's
		// viewDidLayoutSubviews (SDL_WINDOWEVENT_RESIZED). Lay out now, or touches are mapped
		// through a stale (even portrait) size and miss every button.
		[root setNeedsLayout];
		[root layoutIfNeeded];
	}
}

@implementation OpenRuneSceneDelegate
#if !TARGET_OS_TV // tvOS scenes never rotate or resize
- (void)windowScene:(UIWindowScene*)windowScene
	didUpdateCoordinateSpace:(id<UICoordinateSpace>)previousCoordinateSpace
	interfaceOrientation:(UIInterfaceOrientation)previousInterfaceOrientation
	traitCollection:(UITraitCollection*)previousTraitCollection
{
	FitWindowsToScene(windowScene);
}
#endif
@end

static UIWindowScene* ConnectedWindowScene()
{
	for (UIScene* scene in UIApplication.sharedApplication.connectedScenes)
	{
		if ([scene isKindOfClass:UIWindowScene.class])
			return (UIWindowScene*)scene;
	}
	return nil;
}

void SDL2AttachWindowToScene(SDL_Window* window)
{
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (!SDL_GetWindowWMInfo(window, &info) || info.subsystem != SDL_SYSWM_UIKIT || !info.info.uikit.window)
		return;

	// SDL starts the game from the launch callback; the scene may connect a moment later.
	UIWindowScene* scene = ConnectedWindowScene();
	for (int attempt = 0; !scene && attempt < 200; attempt++)
	{
		CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, true);
		scene = ConnectedWindowScene();
	}
	if (!scene)
	{
		SDL_Log("Open Rune: no UIWindowScene connected; the window may stay invisible");
		return;
	}

	UIWindow* uiWindow = info.info.uikit.window;
	uiWindow.windowScene = scene;
	if ([scene.delegate isKindOfClass:OpenRuneSceneDelegate.class])
	{
		OpenRuneSceneDelegate* delegate = (OpenRuneSceneDelegate*)scene.delegate;
		delegate.window = uiWindow;
#if !TARGET_OS_TV
		if (!delegate.safeProbe)
		{
			// Below the game window, transparent and untouchable: only its safe area is used.
			UIWindow* probe = [[UIWindow alloc] initWithWindowScene:scene];
			probe.windowLevel = UIWindowLevelNormal - 1;
			probe.backgroundColor = UIColor.blackColor;
			probe.userInteractionEnabled = NO;
			UIViewController* controller = [[UIViewController alloc] init];
			controller.view = [[OpenRuneSafeAreaProbe alloc] initWithFrame:scene.coordinateSpace.bounds];
			controller.view.backgroundColor = UIColor.blackColor;
			probe.rootViewController = controller;
			probe.hidden = NO;
			delegate.safeProbe = probe;
		}
#endif
	}
	// Match the scene now; OpenRuneSceneDelegate keeps it matched when the scene changes later.
	FitWindowsToScene(scene);
}

// Video > Screen area (iPhone/iPad). Applies immediately.
void SDL2SetFillScreen(bool fill)
{
	if (fill == FillScreen)
		return;
	FillScreen = fill;
	for (UIScene* scene in UIApplication.sharedApplication.connectedScenes)
	{
		if ([scene isKindOfClass:UIWindowScene.class])
			FitWindowsToScene((UIWindowScene*)scene);
	}
}

// SDL_SetWindowFullscreen(DESKTOP) resets SDL's cached window size to the screen's desktop mode,
// which UIKit reports in portrait (e.g. 440x956 for a landscape 956x440 window). SDL only corrects
// it on its next view layout, so depending on timing touches stayed mapped through the portrait
// size and missed every button. Lay the view out now so SDL receives the real size.
void SDL2SyncWindowSize(SDL_Window* window)
{
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (!SDL_GetWindowWMInfo(window, &info) || info.subsystem != SDL_SYSWM_UIKIT || !info.info.uikit.window)
		return;
	UIView* view = info.info.uikit.window.rootViewController.view;
	view.frame = info.info.uikit.window.bounds;
	[view setNeedsLayout];
	[view layoutIfNeeded];
}
