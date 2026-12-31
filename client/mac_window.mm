#include "mac_window.hpp"
#include "canvas.hpp"
#include "debug_menu.hpp"
#include "play_ui.hpp"
#import <AppKit/AppKit.h>
#include <algorithm>
#include <cmath>

namespace
{
  using sky::EventKind;
  using sky::InputEvent;

  NSWindow* gameWindow;
  sky::Controls* controls;
  bool quitting;

  unsigned virtual_key(NSEvent* event)
  {
    NSString* chars = event.charactersIgnoringModifiers;
    if (!chars.length)
      return 0;
    const unichar c = [chars characterAtIndex:0];
    if (c >= NSF1FunctionKey && c <= NSF12FunctionKey)
      return VK_F1 + c - NSF1FunctionKey;
    if (c >= 'a' && c <= 'z')
      return c - 'a' + 'A';
    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
      return c;
    switch (c)
    {
      case NSUpArrowFunctionKey: return VK_UP;
      case NSDownArrowFunctionKey: return VK_DOWN;
      case NSLeftArrowFunctionKey: return VK_LEFT;
      case NSRightArrowFunctionKey: return VK_RIGHT;
      case NSPageUpFunctionKey: return VK_PRIOR;
      case NSPageDownFunctionKey: return VK_NEXT;
      case NSHomeFunctionKey: return VK_HOME;
      case NSEndFunctionKey: return VK_END;
      case NSHelpFunctionKey:
      case NSInsertFunctionKey: return VK_INSERT;
      case NSDeleteFunctionKey: return VK_DELETE;
      case NSDeleteCharacter:
      case NSBackspaceCharacter: return VK_BACK;
      case NSBackTabCharacter:
      case NSTabCharacter: return VK_TAB;
      case NSEnterCharacter:
      case NSCarriageReturnCharacter: return VK_RETURN;
      case 0x1b: return VK_ESCAPE;
      case ' ': return VK_SPACE;
    }
    NSString* plain = [event charactersByApplyingModifiers:0];
    const auto digit = plain.length ? [plain characterAtIndex:0] : 0;
    return digit >= '0' && digit <= '9' ? digit : 0;
  }

  void characters(NSString* text, bool repeat)
  {
    for (NSUInteger i = 0; i < text.length; ++i)
    {
      const unichar unit = [text characterAtIndex:i];
      if (unit < 0x20 || (unit >= 0x7f && unit < 0xa0) || (unit >= NSUpArrowFunctionKey && unit <= NSModeSwitchFunctionKey))
        continue;
      unsigned code = unit;
      if (CFStringIsSurrogateHighCharacter(unit))
      {
        if (++i == text.length)
          break;
        code = CFStringGetLongCharacterForSurrogatePair(unit, [text characterAtIndex:i]);
      }
      sky::dispatch({.kind = EventKind::text, .code = code, .repeat = repeat});
    }
  }

  void menu_bar()
  {
    auto* bar = [NSMenu new];
    auto* app = [[NSMenu alloc] initWithTitle:@"Sky Race"];
    [bar addItemWithTitle:@"Sky Race" action:nullptr keyEquivalent:@""].submenu = app;
    [app addItemWithTitle:@"Hide Sky Race" action:@selector(hide:) keyEquivalent:@"h"];
    [app addItem:NSMenuItem.separatorItem];
    [app addItemWithTitle:@"Quit Sky Race" action:@selector(terminate:) keyEquivalent:@"q"];
    auto* window = [[NSMenu alloc] initWithTitle:@"Window"];
    [bar addItemWithTitle:@"Window" action:nullptr keyEquivalent:@""].submenu = window;
    [window addItemWithTitle:@"Minimize" action:@selector(performMiniaturize:) keyEquivalent:@"m"];
    [window addItemWithTitle:@"Close" action:@selector(performClose:) keyEquivalent:@"w"];
    NSApp.mainMenu = bar;
    NSApp.windowsMenu = window;
  }
}

@interface SkyGameView : NSView <NSApplicationDelegate, NSWindowDelegate>
{
  NSEventModifierFlags _modifiers;
  unsigned _leftButton;
  float _scroll;
}
@property(nonatomic, assign) sky::MacWindow* client;
@end

@implementation SkyGameView
- (BOOL)acceptsFirstResponder
{
  return YES;
}

- (BOOL)performKeyEquivalent:(NSEvent*)event
{
  if ((event.modifierFlags & NSEventModifierFlagCommand) && virtual_key(event) == 'I')
  {
    if (!event.isARepeat)
    {
      sky::dispatch({EventKind::keyDown, VK_INSERT});
      sky::dispatch({EventKind::keyUp, VK_INSERT});
    }
    return YES;
  }
  return [super performKeyEquivalent:event];
}

- (void)keyDown:(NSEvent*)event
{
  if (const auto key = virtual_key(event))
    sky::dispatch({.kind = EventKind::keyDown, .code = key, .repeat = event.isARepeat != NO});
  if (!(event.modifierFlags & (NSEventModifierFlagCommand | NSEventModifierFlagControl)))
    characters(event.characters, event.isARepeat);
}

- (void)keyUp:(NSEvent*)event
{
  if (const auto key = virtual_key(event))
    sky::dispatch({EventKind::keyUp, key});
}

- (void)flagsChanged:(NSEvent*)event
{
  const auto flags = event.modifierFlags;
  const auto changed = flags ^ _modifiers;
  _modifiers = flags;
  const auto modifier = [&](NSEventModifierFlags flag, unsigned key)
  {
    if (changed & flag)
      sky::dispatch({flags & flag ? EventKind::keyDown : EventKind::keyUp, key});
  };
  modifier(NSEventModifierFlagShift, VK_SHIFT);
  modifier(NSEventModifierFlagControl, VK_CONTROL);
  modifier(NSEventModifierFlagOption, VK_MENU);
  modifier(NSEventModifierFlagCommand, VK_LWIN);
}

- (InputEvent)pointer:(NSEvent*)event kind:(EventKind)kind
{
  const NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
  return {kind, 0, static_cast<int>(std::floor(p.x)), static_cast<int>(std::floor(self.bounds.size.height - p.y))};
}

- (void)mouseMoved:(NSEvent*)event
{
  sky::dispatch([self pointer:event kind:EventKind::move]);
}

- (void)mouseEntered:(NSEvent*)event
{
  [self mouseMoved:event];
}

- (void)mouseExited:(NSEvent*)event
{
  sky::dispatch({EventKind::leave});
}

- (void)mouseDragged:(NSEvent*)event
{
  [self mouseMoved:event];
}

- (void)rightMouseDragged:(NSEvent*)event
{
  [self mouseMoved:event];
}

- (void)otherMouseDragged:(NSEvent*)event
{
  [self mouseMoved:event];
}

- (void)button:(unsigned)code event:(NSEvent*)event down:(BOOL)down
{
  auto input = [self pointer:event kind:down ? EventKind::press : EventKind::release];
  input.code = code;
  input.twice = down && code == VK_LBUTTON && event.clickCount == 2;
  sky::dispatch(input);
}

- (void)mouseDown:(NSEvent*)event
{
  _leftButton = event.modifierFlags & NSEventModifierFlagOption ? VK_MBUTTON : VK_LBUTTON;
  [self button:_leftButton event:event down:YES];
}

- (void)mouseUp:(NSEvent*)event
{
  if (_leftButton)
    [self button:_leftButton event:event down:NO];
  _leftButton = 0;
}

- (void)rightMouseDown:(NSEvent*)event
{
  [self button:VK_RBUTTON event:event down:YES];
}

- (void)rightMouseUp:(NSEvent*)event
{
  [self button:VK_RBUTTON event:event down:NO];
}

- (void)otherMouseDown:(NSEvent*)event
{
  if (event.buttonNumber == 2)
    [self button:VK_MBUTTON event:event down:YES];
}

- (void)otherMouseUp:(NSEvent*)event
{
  if (event.buttonNumber == 2)
    [self button:VK_MBUTTON event:event down:NO];
}

- (void)scrollWheel:(NSEvent*)event
{
  auto input = [self pointer:event kind:EventKind::wheel];
  input.turns = static_cast<float>(event.scrollingDeltaY);
  if (event.hasPreciseScrollingDeltas)
  {
    if (event.phase == NSEventPhaseBegan)
      _scroll = 0;
    _scroll += input.turns / 32.f;
    input.turns = std::trunc(_scroll);
    _scroll -= input.turns;
  }
  if (input.turns)
    sky::dispatch(input);
}

- (void)windowDidResize:(NSNotification*)notification
{
  const auto size = self.bounds.size;
  _client->width = static_cast<int>(std::lround(size.width));
  _client->height = static_cast<int>(std::lround(size.height));
  controls->resized = true;
}

- (void)windowDidResignKey:(NSNotification*)notification
{
  _leftButton = 0;
  _modifiers = 0;
  _scroll = 0;
  sky::dispatch({EventKind::blur});
}

- (void)applicationDidResignActive:(NSNotification*)notification
{
  if (self.window.keyWindow)
    [self windowDidResignKey:notification];
}

- (BOOL)windowShouldClose:(NSWindow*)sender
{
  quitting = true;
  return NO;
}

- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication*)sender
{
  // Leave termination to the game loop so C++ session and renderer destructors run.
  quitting = true;
  return NSTerminateCancel;
}
@end

namespace sky
{
  void dispatch(const InputEvent& e)
  {
    auto& keys = *controls;
    if (e.kind == EventKind::release && e.code == VK_MBUTTON)
      keys.looking = false;
    auto* debug = DebugMenu::current();
    if (debug && debug->message(e))
      return;
    if (e.kind == EventKind::keyDown && keys.down[VK_LWIN] && e.code != VK_INSERT)
      return;
    const bool visible = debug && debug->visible();
    if (!visible || e.kind == EventKind::blur)
      ui::message(e);
    switch (e.kind)
    {
      case EventKind::keyDown:
      case EventKind::keyUp:
        if (!e.repeat)
          keys.input(e.code, e.kind == EventKind::keyDown);
        break;
      case EventKind::press:
        if (e.code == VK_MBUTTON && !keys.modal && !visible)
        {
          keys.looking = true;
          keys.lastX = e.x;
          keys.lastY = e.y;
        }
        break;
      case EventKind::move:
        if (keys.looking)
        {
          keys.dx += e.x - keys.lastX;
          keys.dy += e.y - keys.lastY;
          keys.lastX = e.x;
          keys.lastY = e.y;
        }
        break;
      case EventKind::release:
        if (!keys.modal && (e.code == VK_LBUTTON || e.code == VK_RBUTTON))
        {
          keys.context = e.code == VK_RBUTTON;
          keys.clicked = !keys.context;
          keys.clickX = e.x;
          keys.clickY = e.y;
        }
        break;
      case EventKind::blur:
        keys.clear();
        keys.pause = true;
        break;
      case EventKind::wheel:
      case EventKind::leave:
      case EventKind::text:
        break;
    }
  }

  void open_window(MacWindow& client, Controls& input, bool hidden)
  {
    controls = &input;
    quitting = false;
    if (hidden)
    {
      client.view = nullptr;
      return;
    }
    [NSApplication sharedApplication];
    [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    menu_bar();
    [NSApp finishLaunching];
    const auto screen = NSScreen.mainScreen.visibleFrame.size;
    client.width = std::max(720, static_cast<int>(std::min({1440., screen.width - 60, (screen.height - 90) * 16 / 9})));
    client.height = std::max(460, client.width * 9 / 16);
    const auto rect = NSMakeRect(0, 0, client.width, client.height);
    const auto style = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable;
    gameWindow = [[NSWindow alloc] initWithContentRect:rect styleMask:style backing:NSBackingStoreBuffered defer:NO];
    gameWindow.releasedWhenClosed = NO;
    gameWindow.title = @"Storm Hawks  |  Sky Race   -   Offline";
    gameWindow.contentMinSize = NSMakeSize(720, 460);
    gameWindow.acceptsMouseMovedEvents = YES;
    auto* view = [[SkyGameView alloc] initWithFrame:rect];
    view.client = &client;
    client.view = (__bridge void*)view;
    const auto tracking = NSTrackingMouseEnteredAndExited | NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect;
    [view addTrackingArea:[[NSTrackingArea alloc] initWithRect:NSZeroRect options:tracking owner:view userInfo:nil]];
    gameWindow.contentView = view;
    gameWindow.delegate = view;
    NSApp.delegate = view;
    [gameWindow makeFirstResponder:view];
    [gameWindow center];
    [gameWindow makeKeyAndOrderFront:nil];
    if (@available(macOS 14.0, *))
      [NSApp activate];
    else
      [NSApp activateIgnoringOtherApps:YES];
  }

  bool pump_events()
  {
    if (!gameWindow)
      return true;
    while (!quitting)
    {
      @autoreleasepool
      {
        const bool suspended = gameWindow.miniaturized || NSApp.hidden;
        if (suspended && !controls->pause)
          dispatch({EventKind::blur});
        NSDate* until = suspended ? [NSDate dateWithTimeIntervalSinceNow:.25] : NSDate.distantPast;
        NSEvent* event = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:until inMode:NSDefaultRunLoopMode dequeue:YES];
        if (!event)
        {
          if (suspended)
            continue;
          [NSApp updateWindows];
          return !quitting;
        }
        // AppKit normally swallows key releases while Command is down.
        if (event.type == NSEventTypeKeyUp && event.window == gameWindow && (event.modifierFlags & NSEventModifierFlagCommand))
          [gameWindow.contentView keyUp:event];
        else
          [NSApp sendEvent:event];
      }
    }
    return false;
  }

  void close_window()
  {
    if (gameWindow)
    {
      NSApp.delegate = nil;
      gameWindow.delegate = nil;
      [gameWindow close];
      gameWindow = nil;
    }
    controls = nullptr;
  }
}
