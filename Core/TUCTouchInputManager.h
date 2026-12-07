//
//  TUCTouchInputManager.h
//  Touch Up Core
//
//  Created by Sebastian Hueber on 03.02.23.
//

#import <AppKit/AppKit.h>
#import "TUCTouchInputManager-C.h"
#import "TUCTouchDelegate.h"
#import "TUCTouch.h"

NS_ASSUME_NONNULL_BEGIN



@interface TUCTouchInputManager : NSObject

@property (weak, nonatomic) id<TUCTouchDelegate> delegate;

@property (strong, atomic) NSMutableSet<TUCTouch *> *touchSet;

/// Product name of the touchscreen being read, or nil when none is connected.
@property (nullable, readonly, copy) NSString *connectedTouchscreenName;

/// YES while the HID manager could not be opened, so touch data can't be read (often missing Input Monitoring).
@property (readonly) BOOL hidManagerOpenFailed;

/**
 Allows to deactiate that the framework processes touches to post them as mouse events.
 The default value is YES.
 */
@property BOOL postMouseEvents;


/**
 The maximal distance in mm that two taps may be apart from each other to count as double click
 */
@property CGFloat doubleClickTolerance;

/**
 How long the user has to hold before a drag gesture turns into holdAndDrag.
 */
@property NSTimeInterval holdDuration;

/**
 If a touch is no longer reported by the screen, wait for this number of incoming reports bevore deleting it from the touch set.
 */
@property NSInteger errorResistance;


/**
 If a touchscreen sometimes sends invalid touch data at location (0,0), activate this option to ignore them
 */
@property BOOL ignoreOriginTouches;

/**
 Enables/disables inertial scrolling after a finger lifts.
 Default value is YES.
 */
@property BOOL scrollInertiaEnabled;

/**
 Hides the pointer while scrolling. Default value is YES.
 */
@property (nonatomic) BOOL hidesCursorWhileScrolling;

/**
 Controls how quickly inertial scrolling slows down per 60Hz frame.
 Default matches the built-in tuning (0.95).
 */
@property CGFloat scrollInertiaDecelerationPerFrame;

/**
 Scales how far inertial scrolling glides after liftoff (1.0 = unchanged).
 */
@property CGFloat scrollInertiaVelocityMultiplier;

/**
 Controls how fast regular drag-to-scroll moves relative to finger travel.
 1.0 keeps the original speed.
 */
@property CGFloat scrollSpeedMultiplier;

/**
 How far a pinch zooms for the same finger spread: 1 zooms exactly with the fingers. Default 1.5.
 */
@property (nonatomic) CGFloat pinchZoomSpeed;

/**
 Enables/disables three-finger swipe recognition.
 Default value is YES.
 */
@property BOOL threeFingerSwipeEnabled;

/**
 Enables/disables switching spaces with a three-finger swipe left or right.
 Default value is YES.
 */
@property BOOL threeFingerSwipeSpacesEnabled;

/**
 Drags sliders, scroll bars, splitters and window title bars as soon as the finger moves, instead of
 scrolling unless the finger held still first. Uses Accessibility to see what is under the finger.
 Default value is YES.
 */
@property BOOL dragsControlsDirectly;

/**
 Helps with targets smaller than a fingertip: a finger near a divider, a window's edge or corner, or
 a window's close, minimize or zoom button gets it, the top of a window drags it in apps that don't
 report a title bar, and Mission Control's desktop close buttons are shown (by holding Option) while
 a finger is on the row of desktops.
 Default value is YES.
 */
@property BOOL assistsSmallTargets;

/**
 Enables/disables four-finger swipe up recognition for the floating keyboard.
 Default value is YES.
 */
@property BOOL fourFingerSwipeUpKeyboardEnabled;

/**
 Shortcut chord held while a five-finger long press is active. Empty string disables the gesture.
 Example: "fn" or "cmd+shift".
 */
@property (copy) NSString *fiveFingerHoldShortcutSpec;

/**
 Shortcut sequence fired by a four-finger swipe left. Empty string disables the gesture.
 Example: "cmd+a, delete".
 */
@property (copy) NSString *fourFingerSwipeLeftSequenceSpec;

@property (readonly) NSInteger debugProcessFrameID;
@property (readonly) NSInteger debugActiveTouchCount;
@property (readonly) BOOL debugThreeFingerTracking;
@property (readonly) BOOL debugThreeFingerTriggered;
@property (readonly) NSInteger debugThreeFingerTouchCount;
@property (readonly) NSInteger debugThreeFingerUpwardTouchCount;
@property (readonly) CGFloat debugThreeFingerVerticalTravelMM;
@property (readonly) CGFloat debugThreeFingerHorizontalTravelMM;


//[LAS] restore mouse location property
@property BOOL restoreMouseLocation;
//[LAS] saved cursor properties
@property BOOL hasSavedCursorLocation;
@property CGPoint savedCursorLocation;

- (void)start;

- (void)stop;



- (CGPoint)convertScreenPointRelativeToAbsolute:(CGPoint)relativePoint;


- (void)triggerSystemAccessibilityAccessAlert;

/**
 Presses and releases a single key, wrapped in key events for the modifiers in `flags`
 (control, option, shift, command).
 */
- (void)performKeyCode:(CGKeyCode)keyCode modifierFlags:(CGEventFlags)flags;

@end

NS_ASSUME_NONNULL_END
