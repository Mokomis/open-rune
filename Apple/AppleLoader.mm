// Start-up loader for tvOS / iOS: black screen, Open Rune emblem and a gold ring with a running
// arc above the game window until the engine draws its first frame.
//
// The engine loads on the main thread, so UIKit cannot run its loop meanwhile. Core Animation
// still runs committed animations in the render server, which keeps the arc turning.

#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include <AL/alc.h>
#include <AL/alext.h>

static UIWindow* LoaderWindow = nil;

static UIWindowScene* LoaderScene()
{
	for (UIScene* scene in UIApplication.sharedApplication.connectedScenes)
	{
		if ([scene isKindOfClass:UIWindowScene.class])
			return (UIWindowScene*)scene;
	}
	return nil;
}

void OpenRuneAppleShowLoader()
{
	if (LoaderWindow)
		return;

	// The launch callback can run before the scene connects; give it a moment.
	UIWindowScene* scene = LoaderScene();
	for (int attempt = 0; !scene && attempt < 200; attempt++)
	{
		CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, true);
		scene = LoaderScene();
	}
	if (!scene)
		return;

	UIWindow* window = [[UIWindow alloc] initWithWindowScene:scene];
	window.windowLevel = UIWindowLevelAlert + 1; // above the SDL game window
	window.userInteractionEnabled = NO;          // input still goes to the game window
	window.backgroundColor = UIColor.blackColor;

	UIViewController* controller = [[UIViewController alloc] init];
	UIView* root = controller.view;
	root.backgroundColor = UIColor.blackColor;

	// Same emblem as the tvOS launch screen (iOS launches plain black), then the ring starts.
	UIImageView* logo = [[UIImageView alloc] initWithImage:[UIImage imageNamed:@"LaunchLogo"]];
	logo.translatesAutoresizingMaskIntoConstraints = NO;
	[root addSubview:logo];

	// Loader: a faint gold ring around the emblem with a bright arc running along it.
	const CGFloat diameter = MAX(logo.image.size.width, logo.image.size.height) * 1.4;
	const CGFloat lineWidth = 3.0;
	UIColor* gold = [UIColor colorWithRed:0.929 green:0.741 blue:0.408 alpha:1.0];
	UIView* ring = [[UIView alloc] init];
	ring.translatesAutoresizingMaskIntoConstraints = NO;
	ring.userInteractionEnabled = NO;
	[root insertSubview:ring belowSubview:logo];

	const CGRect box = CGRectMake(0, 0, diameter, diameter);
	UIBezierPath* circle = [UIBezierPath bezierPathWithOvalInRect:CGRectInset(box, lineWidth, lineWidth)];
	CAShapeLayer* track = [CAShapeLayer layer];
	track.frame = box;
	track.path = circle.CGPath;
	track.fillColor = UIColor.clearColor.CGColor;
	track.strokeColor = [gold colorWithAlphaComponent:0.18].CGColor;
	track.lineWidth = lineWidth;
	[ring.layer addSublayer:track];

	CAShapeLayer* arc = [CAShapeLayer layer];
	arc.frame = box;
	arc.path = circle.CGPath;
	arc.fillColor = UIColor.clearColor.CGColor;
	arc.strokeColor = gold.CGColor;
	arc.lineWidth = lineWidth;
	arc.lineCap = kCALineCapRound;
	arc.strokeStart = 0.0;
	arc.strokeEnd = 0.22;
	arc.shadowColor = gold.CGColor;
	arc.shadowRadius = 6.0;
	arc.shadowOpacity = 0.8;
	arc.shadowOffset = CGSizeZero;
	[ring.layer addSublayer:arc];

	// Runs in the render server, so it keeps turning while the engine blocks the main thread.
	CABasicAnimation* spin = [CABasicAnimation animationWithKeyPath:@"transform.rotation.z"];
	spin.fromValue = @0.0;
	spin.toValue = @(2.0 * M_PI);
	spin.duration = 1.4;
	spin.repeatCount = HUGE_VALF;
	spin.removedOnCompletion = NO;
	[arc addAnimation:spin forKey:@"spin"];

	[NSLayoutConstraint activateConstraints:@[
		[logo.centerXAnchor constraintEqualToAnchor:root.safeAreaLayoutGuide.centerXAnchor],
		[logo.centerYAnchor constraintEqualToAnchor:root.safeAreaLayoutGuide.centerYAnchor],
		[ring.centerXAnchor constraintEqualToAnchor:logo.centerXAnchor],
		[ring.centerYAnchor constraintEqualToAnchor:logo.centerYAnchor],
		[ring.widthAnchor constraintEqualToConstant:diameter],
		[ring.heightAnchor constraintEqualToConstant:diameter],
	]];

	window.rootViewController = controller;
	window.hidden = NO;
	LoaderWindow = window;

	// Let UIKit lay out and commit the window before the engine blocks the main thread.
	CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.05, true);
	[CATransaction flush];
}

void OpenRuneAppleHideLoader()
{
	if (!LoaderWindow)
		return;
	// Called after every engine frame. Frames are presented one frame late and the first ones may
	// still be blank, so keep the loader until the menu is surely on screen (no grey flash).
	static int frames = 0;
	if (++frames < 12)
		return;
	UIWindow* window = LoaderWindow;
	LoaderWindow = nil;
	[UIView animateWithDuration:0.3
		animations:^{ window.alpha = 0.0; }
		completion:^(BOOL) { window.hidden = YES; }];
}

// iOS/tvOS forbid GPU work while the app is in the background: Metal rejects it, MoltenVK loses
// the device and the engine then waits forever for that frame, so the game came back black and
// frozen. The engine calls this before every frame; while backgrounded it renders nothing and
// keeps the run loop (events, scene changes) going until the app is active again.
// Sound is paused too: OpenAL keeps mixing the sounds that were playing, so without this the
// game stayed audible from the background.
bool OpenRuneAppleWaitWhileBackground()
{
	if (UIApplication.sharedApplication.applicationState != UIApplicationStateBackground)
		return false;

	ALCdevice* device = nullptr;
	if (ALCcontext* context = alcGetCurrentContext())
		device = alcGetContextsDevice(context);
	auto pause = device && alcIsExtensionPresent(device, "ALC_SOFT_pause_device") ? (LPALCDEVICEPAUSESOFT)alcGetProcAddress(device, "alcDevicePauseSOFT") : nullptr;
	auto resume = pause ? (LPALCDEVICERESUMESOFT)alcGetProcAddress(device, "alcDeviceResumeSOFT") : nullptr;
	if (pause && resume)
		pause(device);

	while (UIApplication.sharedApplication.applicationState == UIApplicationStateBackground)
		CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.1, true);

	if (pause && resume)
		resume(device);
	return true;
}

// Rune scales its 2D canvas (HUD, subtitles, messages) by whole steps so that it looks like a
// 1024x768 monitor. A phone screen is a fraction of that size, so the text became ~1.5 mm tall;
// on iPhone the canvas targets a 480-line screen instead (about twice the size). iPad and
// Apple TV keep the original target.
int OpenRuneAppleCanvasTargetHeight(int original)
{
#if TARGET_OS_TV
	return original;
#else
	return UIDevice.currentDevice.userInterfaceIdiom == UIUserInterfaceIdiomPhone ? 480 : original;
#endif
}
