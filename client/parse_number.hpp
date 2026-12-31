#pragma once
#include <charconv>
#include <string_view>
#include <type_traits>
#ifdef __APPLE__
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <string>
#include <xlocale.h>
#endif

namespace sky
{
  template <typename T> bool parse_number(std::string_view text, T& value, int base = 10)
  {
    if (text.empty())
      return false;
    const auto end = text.data() + text.size();
    std::from_chars_result parsed;
    if constexpr (std::is_same_v<T, float>)
    {
#ifdef __APPLE__
      // The macOS 14 libc++ lacks floating-point from_chars. Keep its decimal grammar and C locale.
      if (text.front() == '+' || text.find_first_not_of("0123456789.eE+-") != text.npos)
        return false;
      struct Locale
      {
        locale_t handle = newlocale(LC_NUMERIC_MASK, "C", nullptr);
        ~Locale()
        {
          if (handle)
            freelocale(handle);
        }
      };
      static const Locale locale;
      if (!locale.handle)
        return false;
      const std::string token(text);
      char* next;
      errno = 0;
      value = strtof_l(token.c_str(), &next, locale.handle);
      return next == token.data() + token.size() && std::isfinite(value) && !(errno == ERANGE && value == 0);
#else
      parsed = std::from_chars(text.data(), end, value);
#endif
    }
    else
      parsed = std::from_chars(text.data(), end, value, base);
    return parsed.ec == std::errc{} && parsed.ptr == end;
  }
}
