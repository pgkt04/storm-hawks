#include "mac_window.hpp"
#import <AppKit/AppKit.h>
#import <Security/Security.h>
#include <algorithm>
#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <string_view>
#include <unistd.h>

namespace
{
  using namespace sky;

  void require_sandbox()
  {
    SecTaskRef task = SecTaskCreateFromSelf(nullptr);
    if (!task)
      throw std::runtime_error("Cannot inspect Sky Race entitlements");
    const auto enabled = [task](CFStringRef key)
    {
      CFTypeRef value = SecTaskCopyValueForEntitlement(task, key, nullptr);
      const bool result = value == kCFBooleanTrue;
      if (value)
        CFRelease(value);
      return result;
    };
    const bool offline = enabled(CFSTR("com.apple.security.app-sandbox")) && !enabled(CFSTR("com.apple.security.network.client")) &&
                         !enabled(CFSTR("com.apple.security.network.server"));
    CFRelease(task);
    if (!offline)
      throw std::runtime_error("Sky Race requires its offline app sandbox. Rebuild the app with client/build.sh.");
  }

  Path profile(const std::wstring& test, const char* batch)
  {
    if (test.empty())
    {
      NSURL* support = [NSFileManager.defaultManager URLForDirectory:NSApplicationSupportDirectory inDomain:NSUserDomainMask
                                                 appropriateForURL:nil create:YES error:nil];
      if (!support)
        throw std::runtime_error("Cannot locate Application Support");
      return Path(support.fileSystemRepresentation) / "SkyRace";
    }
    NSUUID* check = batch ? [[NSUUID alloc] initWithUUIDString:[NSString stringWithUTF8String:batch]] : NSUUID.UUID;
    if (!check)
      throw std::invalid_argument("Expected a check session UUID");
    return Path(NSTemporaryDirectory().fileSystemRepresentation) / (std::string("SkyRace-") + check.UUIDString.UTF8String);
  }

  struct SessionLock
  {
    int fd = open(".", O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_EXLOCK | O_NONBLOCK);

    SessionLock()
    {
      if (fd < 0)
        throw std::runtime_error("Cannot lock the pilot folder. Is Sky Race already running?");
    }

    SessionLock(const SessionLock&) = delete;
    SessionLock& operator=(const SessionLock&) = delete;

    ~SessionLock()
    {
      close(fd);
    }
  };
}

int main(int argc, char** argv)
{
  @autoreleasepool
  {
    const bool checking = argc > 1;
    std::ofstream log;
    try
    {
      require_sandbox();
      std::wstring test;
      if (checking)
      {
        constexpr std::string_view modes[]{"--menu", "--smoke", "--race", "--cave", "--rivals", "--reload", "--abandon", "--ghost",
                                           "--features", "--saved"};
        const std::string_view mode(argv[1]);
        if (argc > 3 || std::ranges::find(modes, mode) == std::end(modes))
          throw std::invalid_argument("Use client/build.sh --check to run the offline checks");
        test.assign(mode.begin(), mode.end());
      }
      const auto saves = profile(test, argc == 3 ? argv[2] : nullptr);
      std::filesystem::create_directories(saves);
      std::filesystem::current_path(saves);
      SessionLock lock;
      if (checking)
        std::cout << argv[1] << ": " << saves.string() << std::endl;
      log.open("client.log");
      if (!log)
        throw std::runtime_error("Cannot open the game log");
      log << "App Sandbox; no network entitlements" << std::endl;
      const sky::Path resources(NSBundle.mainBundle.resourceURL.fileSystemRepresentation);
      sky::run_client(resources / "data", test, log);
      return 0;
    }
    catch (const std::exception& e)
    {
      log << "Stopped: " << e.what() << std::endl;
      std::cerr << "Sky Race: " << e.what() << std::endl;
      if (!checking)
      {
        [NSApplication sharedApplication];
        NSAlert* alert = [NSAlert new];
        alert.messageText = @"Sky Race could not continue";
        alert.informativeText = [NSString stringWithUTF8String:e.what()];
        [alert runModal];
      }
      return 1;
    }
  }
}
