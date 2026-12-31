#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <memory>
#include <string_view>
#include <type_traits>

namespace sky::mac
{
  struct Release
  {
    void operator()(CFTypeRef object) const
    {
      CFRelease(object);
    }
  };

  template <typename Ref> using Owned = std::unique_ptr<std::remove_pointer_t<Ref>, Release>;

  class Font
  {
    Owned<CFDictionaryRef> m_attributes;

  public:
    Font(CGFloat size, bool bold)
    {
      const Owned<CTFontRef> font(CTFontCreateUIFontForLanguage(bold ? kCTFontUIFontEmphasizedSystem : kCTFontUIFontSystem, size, nullptr));
      const void* keys[]{kCTFontAttributeName, kCTForegroundColorFromContextAttributeName};
      const void* values[]{font.get(), kCFBooleanTrue};
      m_attributes.reset(CFDictionaryCreate(nullptr, keys, values, 2, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks));
    }

    Owned<CTLineRef> line(std::string_view text) const
    {
      const Owned<CFStringRef> string(CFStringCreateWithBytes(
        nullptr, reinterpret_cast<const UInt8*>(text.data()), static_cast<CFIndex>(text.size()), kCFStringEncodingUTF8, false
      ));
      if (!string)
        return {};
      const Owned<CFAttributedStringRef> styled(CFAttributedStringCreate(nullptr, string.get(), m_attributes.get()));
      return Owned<CTLineRef>(CTLineCreateWithAttributedString(styled.get()));
    }
  };
} // namespace sky::mac
