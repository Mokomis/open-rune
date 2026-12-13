// On-screen touch controls for iPhone / iPad: a port of the Android controls (RuneTouchLayout,
// RuneTouchView, RuneControlIcons) with the same layout, artwork and behaviour. They live in a
// transparent UIKit window above the game, are shown only during play (not in menus, cutscenes or
// on the death screen) and hide once a physical controller is used. Apple TV has no touch screen.

#import <TargetConditionals.h>

#if !TARGET_OS_TV
#import <UIKit/UIKit.h>
#import <GameController/GameController.h>
#include <algorithm>
#include <cmath>
#include <initializer_list>

// Engine side (RuneDesktopMenu.cpp).
extern "C" void OpenRuneTouchAction(int control, bool down);
extern "C" void OpenRuneTouchMove(float x, float y);
extern "C" void OpenRuneTouchCamera(float x, float y);
extern "C" void OpenRuneTouchLook(float dx, float dy);

namespace
{
// The first twelve follow Android's RuneTouchLayout; Weapon (next weapon) is Apple-only so far.
enum { MOVE, MENU, USE, BLOCK, ATTACK, KICK, JUMP, THROW, DIVE, LOOK, CAMERA, POWER, WEAPON, COUNT };
NSString* const Names[COUNT] = { @"Move", @"Menu", @"Use", @"Block", @"Attack", @"Kick", @"Jump",
	@"Throw", @"Crouch / Dive", @"Look area", @"Camera", @"Rune Power", @"Weapon" };
const float Width[COUNT] = { 230, 130, 105, 110, 120, 120, 120, 105, 110, 800, 230, 105, 105 };
const float Height[COUNT] = { 230, 60, 105, 110, 120, 120, 120, 105, 110, 750, 230, 105, 105 };

// Same edge-anchored cluster as Android, in 1080-high units. Move starts at 150 instead of 55:
// unlike Android's compact HUD, the original Rune health bar runs along the left edge here.
float DefaultLeft(int i, float w)
{
	const float x[COUNT] = { 150, w - 155, w - 560, w - 130, w - 420, w - 420, w - 270, w - 560, w - 130, w - 800, w - 285, w - 705, w - 705 };
	return x[i];
}
float DefaultTop(int i, float h)
{
	const float y[COUNT] = { h - 340, 24, h - 270, h - 580, h - 380, h - 230, h - 520, h - 420, h - 450, h - 910, h - 340, h - 270, h - 420 };
	return y[i];
}
float Clamp(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }

UIColor* Argb(uint32_t c)
{
	return [UIColor colorWithRed:((c >> 16) & 255) / 255.0 green:((c >> 8) & 255) / 255.0 blue:(c & 255) / 255.0 alpha:((c >> 24) & 255) / 255.0];
}
const uint32_t Gold = 0xffd3af70, Ivory = 0xffeee8db, Dark = 0xff181b1c;

void Line(CGContextRef c, std::initializer_list<CGFloat> p)
{
	auto it = p.begin();
	CGContextBeginPath(c);
	CGContextMoveToPoint(c, it[0], it[1]);
	for (size_t i = 2; i + 1 < p.size(); i += 2)
		CGContextAddLineToPoint(c, it[i], it[i + 1]);
	CGContextStrokePath(c);
}

void FillCircle(CGContextRef c, CGFloat x, CGFloat y, CGFloat r)
{
	CGContextFillEllipseInRect(c, CGRectMake(x - r, y - r, r * 2, r * 2));
}

// RuneControlIcons.draw, in the same 64-unit coordinates.
void Icon(CGContextRef c, int id)
{
	CGContextSetStrokeColorWithColor(c, Argb(Ivory).CGColor);
	CGContextSetFillColorWithColor(c, Argb(Ivory).CGColor);
	CGContextSetLineWidth(c, 4);
	CGContextSetLineCap(c, kCGLineCapRound);
	CGContextSetLineJoin(c, kCGLineJoinRound);
	switch (id)
	{
	case ATTACK:
		Line(c, { -17, 20, 19, -22, 24, -25, 23, -15, -13, 23 });
		Line(c, { -19, 10, -4, 24 });
		Line(c, { -20, 25, -12, 16 });
		break;
	case BLOCK:
		Line(c, { 0, -26, 23, -17, 20, 6, 12, 20, 0, 28, -12, 20, -20, 6, -23, -17, 0, -26 });
		Line(c, { 0, -20, 0, 22 });
		break;
	case KICK: // side-on kicking figure, extended boot and planted rear foot
		FillCircle(c, -14, -23, 5.5);
		CGContextSetLineWidth(c, 6);
		Line(c, { -14, -12, -8, 2, -20, 24 });
		Line(c, { -24, 26, -12, 26 });
		Line(c, { -8, 2, 7, -6, 23, 0 });
		Line(c, { -12, -9, -27, -2 });
		Line(c, { -11, -9, 2, -15 });
		CGContextBeginPath(c);
		CGContextMoveToPoint(c, 19, -4); CGContextAddLineToPoint(c, 28, -3);
		CGContextAddLineToPoint(c, 32, 5); CGContextAddLineToPoint(c, 20, 5);
		CGContextClosePath(c); CGContextFillPath(c);
		break;
	case JUMP: // three ascending tiers
		CGContextSetLineWidth(c, 5);
		Line(c, { -26, 18, 26, 18 });
		Line(c, { -17, 0, 17, 0 });
		Line(c, { -8, -18, 8, -18 });
		break;
	case THROW: // raised axe in a fist; the arc shows the throw
		CGContextSetLineWidth(c, 5);
		Line(c, { -4, 26, 8, -23 });
		CGContextBeginPath(c);
		CGContextMoveToPoint(c, 7, -25); CGContextAddLineToPoint(c, 28, -27);
		CGContextAddQuadCurveToPoint(c, 21, -16, 29, -5); CGContextAddLineToPoint(c, 5, -12);
		CGContextClosePath(c); CGContextFillPath(c);
		CGContextBeginPath(c);
		CGContextMoveToPoint(c, -25, 26); CGContextAddLineToPoint(c, -15, 12); CGContextAddLineToPoint(c, -15, 6);
		CGContextAddLineToPoint(c, -10, 1); CGContextAddLineToPoint(c, 1, 3); CGContextAddLineToPoint(c, 6, 9);
		CGContextAddLineToPoint(c, 3, 17); CGContextAddLineToPoint(c, -6, 20); CGContextAddLineToPoint(c, -13, 29);
		CGContextClosePath(c); CGContextFillPath(c);
		CGContextSetStrokeColorWithColor(c, Argb(Dark).CGColor);
		CGContextSetLineWidth(c, 2.5);
		Line(c, { -10, 7, 2, 9 });
		Line(c, { -11, 12, 0, 14 });
		Line(c, { -6, 3, 4, 8 });
		CGContextSetStrokeColorWithColor(c, Argb(Ivory).CGColor);
		CGContextSetLineWidth(c, 3);
		CGContextBeginPath(c);
		CGContextMoveToPoint(c, -29, -5); CGContextAddQuadCurveToPoint(c, -25, -24, -10, -29);
		CGContextStrokePath(c);
		Line(c, { -17, -29, -10, -29, -11, -22 });
		break;
	case DIVE: // head-first dive
		FillCircle(c, 14, 0, 6);
		CGContextSetLineWidth(c, 9);
		Line(c, { -9, -7, 4, 6 });
		CGContextSetLineWidth(c, 5.5);
		Line(c, { -12, -8, -30, -29 });
		Line(c, { -6, -11, -22, -32 });
		Line(c, { 0, 4, 15, 16, 29, 28 });
		Line(c, { 5, 7, 20, 15, 32, 24 });
		break;
	case USE:
		Line(c, { -17, 8, -22, -4, -18, -9, -10, 0, -10, -23, -5, -26, -3, -24, -3, -5, -3, -30, 3, -31, 5, -28, 5, -5, 5, -25,
			11, -25, 13, -21, 13, -4, 13, -17, 19, -16, 20, -10, 20, 13, 13, 25, -3, 25, -17, 8 });
		break;
	case WEAPON: // sword with a turning arrow: next weapon
		CGContextSetLineWidth(c, 5);
		Line(c, { -20, 22, 8, -20 });       // blade
		Line(c, { -22, 6, -6, 16 });        // crossguard
		Line(c, { -24, 26, -18, 18 });      // grip
		CGContextSetLineWidth(c, 4);
		CGContextBeginPath(c);
		CGContextMoveToPoint(c, 4, 26); CGContextAddQuadCurveToPoint(c, 28, 20, 26, -4);
		CGContextStrokePath(c);
		Line(c, { 19, -2, 26, -6, 31, 1 }); // arrow head
		break;
	case POWER: // rune stone with a central sigil
		Line(c, { 0, -30, 23, -9, 16, 19, 0, 29, -16, 19, -23, -9, 0, -30 });
		Line(c, { -10, -8, 0, -18, 10, -8, 0, 11, -10, -8 });
		Line(c, { 0, 11, 0, 22 });
		break;
	}
}
}

@interface RuneTouchControl : UIView
@property (nonatomic) int control;
@property (nonatomic) CGFloat unit;
- (void)releaseAll;
@end

@implementation RuneTouchControl
{
	NSMutableArray<UITouch*>* touches_;
	UITouch* owner_;
	CGPoint last_;
	CGFloat stickX_, stickY_;
	BOOL pressed_, keyHeld_, centerTap_;
	NSTimeInterval tapDownAt_, lastTapUp_;
	CGPoint tapStart_;
}

- (instancetype)initWithControl:(int)control
{
	if ((self = [super initWithFrame:CGRectZero]))
	{
		_control = control;
		touches_ = [NSMutableArray array];
		self.backgroundColor = UIColor.clearColor;
		self.opaque = NO;
		self.multipleTouchEnabled = YES;
		self.contentMode = UIViewContentModeRedraw;
		self.alpha = control == MENU ? 0.9 : 0.65;
		self.isAccessibilityElement = YES;
		self.accessibilityLabel = Names[control];
	}
	return self;
}

- (BOOL)isStick { return _control == MOVE || _control == CAMERA; }

// ---- Drawing (RuneTouchView.Control.onDraw) ---------------------------------------------------

// Android draws text at a baseline; centre it horizontally and fit it into 74% of the width.
- (void)label:(NSString*)text x:(CGFloat)x baseline:(CGFloat)y size:(CGFloat)size
{
	UIFont* font = [UIFont systemFontOfSize:size];
	NSDictionary* attributes = @{ NSFontAttributeName: font, NSForegroundColorAttributeName: Argb(Ivory) };
	CGFloat width = [text sizeWithAttributes:attributes].width;
	const CGFloat available = self.bounds.size.width * 0.74;
	if (width > available)
	{
		font = [UIFont systemFontOfSize:size * available / width];
		attributes = @{ NSFontAttributeName: font, NSForegroundColorAttributeName: Argb(Ivory) };
		width = [text sizeWithAttributes:attributes].width;
	}
	[text drawAtPoint:CGPointMake(x - width / 2, y - font.ascender) withAttributes:attributes];
}

- (void)drawRect:(CGRect)rect
{
	if (_control == LOOK)
		return;
	CGContextRef c = UIGraphicsGetCurrentContext();
	const CGFloat w = self.bounds.size.width, h = self.bounds.size.height, u = _unit, side = std::min(w, h);
	UIBezierPath* shape = _control == MENU
		? [UIBezierPath bezierPathWithRoundedRect:CGRectMake(2, 2, w - 4, h - 4) cornerRadius:7 * u]
		: [UIBezierPath bezierPathWithOvalInRect:CGRectMake((w - side) / 2 + 2, (h - side) / 2 + 2, side - 4, side - 4)];
	[Argb(pressed_ ? 0xe0473821 : 0xd0181b1c) setFill];
	[shape fill];
	shape.lineWidth = 1.7 * u;
	[Argb(pressed_ ? 0xffffd58b : Gold) setStroke];
	[shape stroke];

	CGContextSaveGState(c);
	[shape addClip];
	if (self.isStick)
	{
		CGContextSetStrokeColorWithColor(c, Argb(Gold).CGColor);
		CGContextSetLineWidth(c, 2 * u);
		if (pressed_)
		{
			const CGFloat r = w * 0.16, x = w / 2 + stickX_ * w * 0.22, y = h / 2 + stickY_ * h * 0.22;
			CGContextStrokeEllipseInRect(c, CGRectMake(x - r, y - r, r * 2, r * 2));
		}
		[self label:_control == MOVE ? @"Move" : @"Look" x:w / 2 baseline:h * 0.55 size:h * 0.12];
	}
	else if (_control == MENU)
	{
		CGContextSetStrokeColorWithColor(c, Argb(Ivory).CGColor);
		CGContextSetLineWidth(c, 2 * u);
		for (CGFloat y : { 0.32, 0.5, 0.68 })
			Line(c, { w * 0.17, h * y, w * 0.34, h * y });
		[self label:@"Menu" x:w * 0.64 baseline:h * 0.65 size:h * 0.37];
	}
	else
	{
		CGContextSaveGState(c);
		CGContextTranslateCTM(c, w / 2, h * 0.37);
		const CGFloat s = side * 0.0085;
		CGContextScaleCTM(c, s, s);
		Icon(c, _control);
		CGContextRestoreGState(c);
		if (_control == DIVE || _control == POWER)
		{
			[self label:_control == DIVE ? @"Crouch /" : @"Rune" x:w / 2 baseline:h * 0.69 size:h * 0.14];
			[self label:_control == DIVE ? @"Dive" : @"Power" x:w / 2 baseline:h * 0.84 size:h * 0.14];
		}
		else
			[self label:Names[_control] x:w / 2 baseline:h * 0.77 size:h * 0.16];
	}
	CGContextRestoreGState(c);
}

// ---- Input (RuneTouchView.Control.onTouchEvent) ----------------------------------------------

- (void)setKey:(BOOL)down
{
	if (keyHeld_ == down || self.isStick || _control == LOOK || _control == MENU)
		return;
	keyHeld_ = down;
	OpenRuneTouchAction(_control, down);
}

- (BOOL)atCenter:(CGPoint)p
{
	const CGFloat w = self.bounds.size.width, h = self.bounds.size.height;
	return std::hypot(p.x - w / 2, p.y - h / 2) <= std::min(w, h) * 0.18;
}

- (void)stick:(CGPoint)p
{
	const CGFloat w = self.bounds.size.width, h = self.bounds.size.height, r = std::min(w, h) * 0.36;
	CGFloat sx = (p.x - w / 2) / r, sy = (p.y - h / 2) / r;
	const CGFloat len = std::hypot(sx, sy);
	if (len > 1) { sx /= len; sy /= len; }
	stickX_ = sx; stickY_ = sy;
	const CGFloat mag = std::hypot(sx, sy), gain = mag <= 0.12 ? 0 : (mag - 0.12) / (0.88 * mag);
	if (_control == MOVE)
		OpenRuneTouchMove(sx * gain, -sy * gain);
	else
	{
		// A phone's stick is small, so a light touch already deflects it fully. Give the camera a
		// quadratic response (fine aim near the centre) and 70% of the full turn speed at the rim.
		const CGFloat x = sx * gain, y = sy * gain, m = std::hypot(x, y), curve = 0.7 * m;
		OpenRuneTouchCamera(x * curve, -y * curve);
	}
	[self setNeedsDisplay];
}

- (void)releaseAll
{
	[self setKey:NO];
	if (owner_ && _control == MOVE) OpenRuneTouchMove(0, 0);
	if (owner_ && _control == CAMERA) OpenRuneTouchCamera(0, 0);
	[touches_ removeAllObjects];
	owner_ = nil;
	stickX_ = stickY_ = 0;
	centerTap_ = NO;
	lastTapUp_ = 0;
	pressed_ = NO;
	[self setNeedsDisplay];
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event
{
	for (UITouch* touch in touches)
	{
		const BOOL first = touches_.count == 0;
		[touches_ addObject:touch];
		pressed_ = YES;
		if (!first)
		{
			if (self.isStick) { centerTap_ = NO; lastTapUp_ = 0; }
			continue;
		}
		owner_ = touch;
		last_ = [touch locationInView:self];
		if (self.isStick)
		{
			centerTap_ = [self atCenter:last_];
			tapDownAt_ = touch.timestamp;
			tapStart_ = last_;
			if (!centerTap_) lastTapUp_ = 0;
			[self stick:last_];
		}
		else
			[self setKey:YES];
	}
	[self setNeedsDisplay];
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event
{
	if (!owner_ || ![touches containsObject:owner_])
		return;
	const CGPoint p = [owner_ locationInView:self];
	if (self.isStick)
	{
		const CGFloat slop = std::max<CGFloat>(10, std::min(self.bounds.size.width, self.bounds.size.height) * 0.035);
		if (![self atCenter:p] || std::hypot(p.x - tapStart_.x, p.y - tapStart_.y) > slop) { centerTap_ = NO; lastTapUp_ = 0; }
		[self stick:p];
	}
	else if (_control == LOOK)
	{
		const CGFloat scale = self.window.screen.scale; // pixel deltas, as on Android
		OpenRuneTouchLook((p.x - last_.x) * scale, (p.y - last_.y) * scale);
	}
	last_ = p;
}

- (void)finishTouches:(NSSet<UITouch*>*)touches
{
	for (UITouch* touch in touches)
	{
		if (![touches_ containsObject:touch])
			continue;
		if (self.isStick && touches_.count == 1)
		{
			// A quick double tap in the centre of the camera stick jumps (Android behaviour).
			const NSTimeInterval now = touch.timestamp;
			if (centerTap_ && now - tapDownAt_ <= 0.22)
			{
				if (lastTapUp_ > 0 && tapDownAt_ - lastTapUp_ <= 0.3)
				{
					lastTapUp_ = 0;
					if (_control == CAMERA)
					{
						OpenRuneTouchAction(JUMP, true);
						dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 80 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{ OpenRuneTouchAction(JUMP, false); });
					}
				}
				else
					lastTapUp_ = now;
			}
			else
				lastTapUp_ = 0;
			centerTap_ = NO;
		}
		[touches_ removeObject:touch];
		if (touches_.count == 0)
		{
			const BOOL menuClick = _control == MENU && owner_ != nil;
			[self setKey:NO];
			if (_control == MOVE) OpenRuneTouchMove(0, 0);
			if (_control == CAMERA) OpenRuneTouchCamera(0, 0);
			owner_ = nil;
			stickX_ = stickY_ = 0;
			pressed_ = NO;
			if (menuClick)
				OpenRuneTouchAction(MENU, true);
		}
		else if (touch == owner_)
		{
			owner_ = touches_.firstObject;
			last_ = [owner_ locationInView:self];
			if (self.isStick) [self stick:last_];
		}
	}
	[self setNeedsDisplay];
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event { [self finishTouches:touches]; }
- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event { [self finishTouches:touches]; }
@end

// ---- Overlay -------------------------------------------------------------------------------

@interface RuneTouchOverlay : UIView
@property (nonatomic, strong) NSArray<RuneTouchControl*>* controls;
- (void)releaseAll;
@end

@implementation RuneTouchOverlay
- (instancetype)initWithFrame:(CGRect)frame
{
	if ((self = [super initWithFrame:frame]))
	{
		self.backgroundColor = UIColor.clearColor;
		self.multipleTouchEnabled = YES;
		NSMutableArray* controls = [NSMutableArray array];
		// The look area goes underneath the buttons, so overlaps never steal action touches.
		RuneTouchControl* look = [[RuneTouchControl alloc] initWithControl:LOOK];
		[self addSubview:look];
		for (int i = 0; i < COUNT; i++)
		{
			RuneTouchControl* control = i == LOOK ? look : [[RuneTouchControl alloc] initWithControl:i];
			if (i != LOOK)
				[self addSubview:control];
			[controls addObject:control];
		}
		_controls = controls;
	}
	return self;
}

- (void)layoutSubviews
{
	[super layoutSubviews];
	// Lay out inside the safe area (notch / Dynamic Island / Home indicator).
	const CGRect area = UIEdgeInsetsInsetRect(self.bounds, self.safeAreaInsets);
	const CGFloat unit = std::max<CGFloat>(0.1, std::min(area.size.width / 1600, area.size.height / 1080));
	const float vw = area.size.width / unit, vh = area.size.height / unit;
	for (int i = 0; i < COUNT; i++)
	{
		const float s = std::max(0.01f, std::min(1.0f, std::min((vw - 32) / Width[i], (vh - 32) / Height[i])));
		const float left = Clamp(DefaultLeft(i, vw), 16, std::max(16.0f, vw - 16 - Width[i] * s));
		const float top = Clamp(DefaultTop(i, vh), 16, std::max(16.0f, vh - 16 - Height[i] * s));
		RuneTouchControl* control = _controls[i];
		control.unit = unit;
		control.frame = CGRectMake(area.origin.x + left * unit, area.origin.y + top * unit, Width[i] * s * unit, Height[i] * s * unit);
		[control setNeedsDisplay];
	}
}

- (void)releaseAll
{
	for (RuneTouchControl* control in _controls)
		[control releaseAll];
}
@end

static UIWindow* TouchWindow = nil;
static RuneTouchOverlay* TouchOverlay = nil;
static bool TouchShown = false;
static NSHashTable<GCController*>* UsedGamepads = nil;

static bool HasInput(GCExtendedGamepad* pad)
{
	for (GCControllerButtonInput* button in @[pad.buttonA, pad.buttonB, pad.buttonX, pad.buttonY,
		pad.leftShoulder, pad.rightShoulder, pad.leftTrigger, pad.rightTrigger, pad.buttonMenu])
	{
		if (button.isPressed)
			return true;
	}
	for (GCControllerDirectionPad* stick in @[pad.leftThumbstick, pad.rightThumbstick, pad.dpad])
	{
		if (std::fabs(stick.xAxis.value) > 0.3f || std::fabs(stick.yAxis.value) > 0.3f)
			return true;
	}
	return false;
}

// A physical pad counts once it has been used. Merely connected is not enough: the iOS simulator
// always exposes a silent "Gamepad", which would otherwise hide the touch controls.
static bool PhysicalGamepadInUse()
{
	if (!UsedGamepads)
		UsedGamepads = [NSHashTable weakObjectsHashTable];
	bool inUse = false;
	for (GCController* controller in GCController.controllers)
	{
		if (!controller.extendedGamepad)
			continue;
		if (![UsedGamepads containsObject:controller] && HasInput(controller.extendedGamepad))
			[UsedGamepads addObject:controller];
		if ([UsedGamepads containsObject:controller])
			inUse = true;
	}
	return inUse;
}

static UIWindowScene* ActiveScene()
{
	for (UIScene* scene in UIApplication.sharedApplication.connectedScenes)
	{
		if ([scene isKindOfClass:UIWindowScene.class])
			return (UIWindowScene*)scene;
	}
	return nil;
}

void OpenRuneAppleUpdateTouchControls(bool playing, bool kick)
{
	// Kick hides while the pawn cannot kick (Laws of Battle off, or a model without the kick).
	if (TouchOverlay && TouchOverlay.controls[KICK].hidden == kick)
	{
		if (!kick)
			[TouchOverlay.controls[KICK] releaseAll];
		TouchOverlay.controls[KICK].hidden = !kick;
	}
	const bool physical = PhysicalGamepadInUse(); // also notices presses made in the menus
	const bool show = playing && !physical;
	if (show == TouchShown)
		return;
	TouchShown = show;
	if (!show)
	{
		[TouchOverlay releaseAll];
		TouchWindow.hidden = YES;
		return;
	}
	if (!TouchWindow)
	{
		UIWindowScene* scene = ActiveScene();
		if (!scene)
		{
			TouchShown = false;
			return;
		}
		TouchWindow = [[UIWindow alloc] initWithWindowScene:scene];
		TouchWindow.windowLevel = UIWindowLevelNormal + 1; // above the game, below the start-up loader
		TouchWindow.backgroundColor = UIColor.clearColor;
		UIViewController* controller = [[UIViewController alloc] init];
		TouchOverlay = [[RuneTouchOverlay alloc] initWithFrame:TouchWindow.bounds];
		TouchOverlay.controls[KICK].hidden = !kick;
		controller.view = TouchOverlay;
		TouchWindow.rootViewController = controller;
	}
	TouchWindow.hidden = NO;
}

#else

void OpenRuneAppleUpdateTouchControls(bool, bool) {}

#endif

#ifdef OPENRUNE_CUTSCENE_SKIP
// ---- Cutscene Skip (CMake option OPENRUNE_CUTSCENE_SKIP) -------------------------------------
// Shown while a script owns the camera. iPhone/iPad: tap it. Apple TV: it only shows the hint;
// the Siri Remote's Select (or a pad's A) does the same (RuneDesktopMenu). Skipping plays the
// cutscene fast to its end instead of cutting it, so its script finishes as it would.

#import <UIKit/UIKit.h>

extern "C" void OpenRuneSkipCutscene();

@interface RuneSkipButton : UIButton
@end
@implementation RuneSkipButton
- (instancetype)init
{
	self = [super initWithFrame:CGRectZero];
	UIColor* gold = [UIColor colorWithRed:0.929 green:0.741 blue:0.408 alpha:1.0];
	self.backgroundColor = [UIColor colorWithWhite:0.05 alpha:0.72];
	self.layer.borderColor = [gold colorWithAlphaComponent:0.8].CGColor;
	self.layer.borderWidth = 1.5;
	self.layer.cornerRadius = 8;
	[self setTitleColor:gold forState:UIControlStateNormal];
	[self setTitleColor:[gold colorWithAlphaComponent:0.6] forState:UIControlStateDisabled];
	self.contentEdgeInsets = UIEdgeInsetsMake(8, 18, 8, 18);
	[self addTarget:self action:@selector(skip) forControlEvents:UIControlEventTouchUpInside];
	return self;
}
- (void)skip
{
	OpenRuneSkipCutscene();
}
@end

static UIWindow* SkipWindow = nil;
static RuneSkipButton* SkipButton = nil;
static int SkipShown = -1; // -1 hidden, 0 offered, 1 fast-forwarding

void OpenRuneAppleUpdateSkipButton(bool cutscene, bool skipping)
{
	const int state = cutscene ? (skipping ? 1 : 0) : -1;
	if (state == SkipShown)
		return;
	SkipShown = state;
	if (state < 0)
	{
		SkipWindow.hidden = YES;
		return;
	}
	if (!SkipWindow)
	{
		UIWindowScene* scene = nil;
		for (UIScene* s in UIApplication.sharedApplication.connectedScenes)
			if ([s isKindOfClass:UIWindowScene.class]) { scene = (UIWindowScene*)s; break; }
		if (!scene)
		{
			SkipShown = -1;
			return;
		}
		SkipWindow = [[UIWindow alloc] initWithWindowScene:scene];
		SkipWindow.windowLevel = UIWindowLevelNormal + 2;
		SkipWindow.backgroundColor = UIColor.clearColor;
		UIViewController* controller = [[UIViewController alloc] init];
		controller.view.backgroundColor = UIColor.clearColor;
		SkipButton = [[RuneSkipButton alloc] init];
		SkipButton.translatesAutoresizingMaskIntoConstraints = NO;
#if TARGET_OS_TV
		SkipButton.userInteractionEnabled = NO; // focus stays with the game; Select skips
		SkipButton.titleLabel.font = [UIFont systemFontOfSize:30 weight:UIFontWeightSemibold];
		const CGFloat inset = 60;
#else
		SkipButton.titleLabel.font = [UIFont systemFontOfSize:17 weight:UIFontWeightSemibold];
		const CGFloat inset = 16;
#endif
		[controller.view addSubview:SkipButton];
		UILayoutGuide* safe = controller.view.safeAreaLayoutGuide;
		[NSLayoutConstraint activateConstraints:@[
			[SkipButton.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-inset],
			[SkipButton.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-inset],
		]];
		SkipWindow.rootViewController = controller;
	}
#if TARGET_OS_TV
	NSString* offer = @"Select: Skip ››";
#else
	NSString* offer = @"Skip ››";
#endif
	[SkipButton setTitle:(state ? @"Skipping ››" : offer) forState:UIControlStateNormal];
	SkipButton.enabled = state == 0;
	SkipWindow.hidden = NO;
}
#endif // OPENRUNE_CUTSCENE_SKIP
