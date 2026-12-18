#pragma once

#include <stdint.h>

#include <string>

#include "roo_locale.h"

namespace roo_locale {

/// Formats @p elapsed_seconds as a past time relative to now.
/// Uses "just now" for the first ten seconds. Rounds down to ten-second
/// increments until one minute, then to whole minutes, hours or days.
/// ROO_LANG_pl selects Polish. All other languages use English.
/// If supplied, @p seconds_until_change receives the positive number of
/// seconds from the given whole-second age to the next label change.
inline std::string FormatTimeAgo(uint32_t elapsed_seconds,
                                 uint32_t* seconds_until_change = nullptr) {
  constexpr uint32_t kTenSeconds = 10;
  constexpr uint32_t kMinute = 60;
  constexpr uint32_t kHour = 60 * kMinute;
  constexpr uint32_t kDay = 24 * kHour;
  const uint32_t unit = elapsed_seconds < kMinute ? kTenSeconds
                        : elapsed_seconds < kHour ? kMinute
                        : elapsed_seconds < kDay  ? kHour
                                                  : kDay;
  if (seconds_until_change != nullptr) {
    *seconds_until_change = unit - elapsed_seconds % unit;
  }
  if (unit == kTenSeconds) {
    const uint32_t seconds = elapsed_seconds / unit * unit;
#if ROO_LANG == ROO_LANG_pl
    return seconds == 0 ? "przed chwilą"
                        : std::to_string(seconds) + " sekund temu";
#else
    return seconds == 0 ? "just now" : std::to_string(seconds) + " seconds ago";
#endif
  }
  const uint32_t count = elapsed_seconds / unit;
#if ROO_LANG == ROO_LANG_pl
  // Polish uses the few form for endings 2–4, except 12–14.
  const uint32_t last = count % 10;
  const bool few = last >= 2 && last <= 4 && count / 10 % 10 != 1;
  const char* suffix;
  if (unit == kMinute) {
    suffix = count == 1 ? " minutę temu" : few ? " minuty temu" : " minut temu";
  } else if (unit == kHour) {
    suffix = count == 1 ? " godzinę temu"
             : few      ? " godziny temu"
                        : " godzin temu";
  } else {
    suffix = count == 1 ? " dzień temu" : " dni temu";
  }
#else
  const char* suffix;
  if (unit == kMinute) {
    suffix = count == 1 ? " minute ago" : " minutes ago";
  } else if (unit == kHour) {
    suffix = count == 1 ? " hour ago" : " hours ago";
  } else {
    suffix = count == 1 ? " day ago" : " days ago";
  }
#endif
  return std::to_string(count) + suffix;
}

}  // namespace roo_locale
