#pragma once

#include <stdint.h>

#include <string>

#include "roo_locale.h"

namespace roo_locale {
namespace internal {

// Unit names in increasing order: seconds, minutes, hours, days.
// Only multiples of ten seconds are displayed.
struct TimeAgoWords {
  const char* now;
  const char* prefix;
  const char* singular[4];
  const char* plural[4];
  const char* suffix;
};

#if ROO_LANG == ROO_LANG_ar
// Arabic expresses one and two without numerals. Larger counts use
// Arabic-Indic digits and the plural noun only for endings 03 through 10.
inline std::string ArabicTimeAgo(uint32_t count, unsigned unit) {
  static constexpr const char* one[] = {"ثانية", "دقيقة", "ساعة", "يوم"};
  static constexpr const char* two[] = {"ثانيتين", "دقيقتين", "ساعتين",
                                        "يومين"};
  static constexpr const char* plural[] = {"ثوانٍ", "دقائق", "ساعات", "أيام"};
  static constexpr const char* digits[] = {"٠", "١", "٢", "٣", "٤",
                                           "٥", "٦", "٧", "٨", "٩"};
  if (count == 0) return "الآن";
  std::string text = "قبل ";
  if (count == 1) return text + one[unit];
  if (count == 2) return text + two[unit];
  for (char digit : std::to_string(count)) {
    text += digits[digit - '0'];
  }
  const uint32_t last = count % 100;
  text += " ";
  if (unit == 3 && last >= 11) return text + "يومًا";
  text += last >= 3 && last <= 10 ? plural[unit] : one[unit];
  return text;
}
#endif

// Select only the language used by this build.
inline std::string TimeAgoText(uint32_t count, unsigned unit) {
#if ROO_LANG == ROO_LANG_ar
  return ArabicTimeAgo(count, unit);
#elif ROO_LANG == ROO_LANG_zh || ROO_LANG == ROO_LANG_zh_Hans
  static constexpr const char* names[] = {"秒前", "分钟前", "小时前", "天前"};
  return count == 0 ? "刚刚" : std::to_string(count) + names[unit];
#else
#if ROO_LANG == ROO_LANG_pl
  static constexpr TimeAgoWords words = {
      "przed chwilą",
      "",
      {"sekundę", "minutę", "godzinę", "dzień"},
      {"sekund", "minut", "godzin", "dni"},
      " temu"};
  static constexpr const char* few[] = {"sekundy", "minuty", "godziny", "dni"};
#elif ROO_LANG == ROO_LANG_ru
  static constexpr TimeAgoWords words = {"только что",
                                         "",
                                         {"секунду", "минуту", "час", "день"},
                                         {"секунд", "минут", "часов", "дней"},
                                         " назад"};
  static constexpr const char* few[] = {"секунды", "минуты", "часа", "дня"};
#elif ROO_LANG == ROO_LANG_fr
  static constexpr TimeAgoWords words = {
      "à l’instant",
      "il y a ",
      {"seconde", "minute", "heure", "jour"},
      {"secondes", "minutes", "heures", "jours"},
      ""};
#elif ROO_LANG == ROO_LANG_es || ROO_LANG == ROO_LANG_es_ES
  static constexpr TimeAgoWords words = {
      "ahora mismo",
      "hace ",
      {"segundo", "minuto", "hora", "día"},
      {"segundos", "minutos", "horas", "días"},
      ""};
#elif ROO_LANG == ROO_LANG_it
  static constexpr TimeAgoWords words = {"poco fa",
                                         "",
                                         {"secondo", "minuto", "ora", "giorno"},
                                         {"secondi", "minuti", "ore", "giorni"},
                                         " fa"};
#elif ROO_LANG == ROO_LANG_de
  static constexpr TimeAgoWords words = {
      "gerade eben",
      "vor ",
      {"Sekunde", "Minute", "Stunde", "Tag"},
      {"Sekunden", "Minuten", "Stunden", "Tagen"},
      ""};
#elif ROO_LANG == ROO_LANG_hi
  static constexpr TimeAgoWords words = {"अभी-अभी",
                                         "",
                                         {"सेकंड", "मिनट", "घंटा", "दिन"},
                                         {"सेकंड", "मिनट", "घंटे", "दिन"},
                                         " पहले"};
#else
  static constexpr TimeAgoWords words = {
      "just now",
      "",
      {"second", "minute", "hour", "day"},
      {"seconds", "minutes", "hours", "days"},
      " ago"};
#endif
  if (count == 0) return words.now;
  const char* name = count == 1 ? words.singular[unit] : words.plural[unit];
#if ROO_LANG == ROO_LANG_pl || ROO_LANG == ROO_LANG_ru
  // Both languages exclude the teens. Only Russian repeats the singular at 21.
  if (count / 10 % 10 != 1) {
    const uint32_t last = count % 10;
    if (last >= 2 && last <= 4) name = few[unit];
#if ROO_LANG == ROO_LANG_ru
    if (last == 1) name = words.singular[unit];
#endif
  }
#endif
  return words.prefix + std::to_string(count) + " " + name + words.suffix;
#endif
}

}  // namespace internal

/// Formats @p elapsed_seconds as a past time relative to now.
/// Uses "just now" for the first ten seconds. Rounds down to ten-second
/// increments until one minute, then to whole minutes, hours or days.
/// Accepts the same ROO_LANG IDs as the built-in calendar locales, with
/// English fallback. The calendar-only ROO_CALENDAR_LOCALE has no effect.
/// If supplied, @p seconds_until_change receives the positive number of
/// seconds from the given whole-second age to the next label change.
inline std::string FormatTimeAgo(uint32_t elapsed_seconds,
                                 uint32_t* seconds_until_change = nullptr) {
  static constexpr uint32_t steps[] = {10, 60, 3600, 86400};
  unsigned unit = 0;
  while (unit < 3 && elapsed_seconds >= steps[unit + 1]) ++unit;
  const uint32_t step = steps[unit];
  const uint32_t remainder = elapsed_seconds % step;
  if (seconds_until_change != nullptr) {
    *seconds_until_change = step - remainder;
  }
  const uint32_t count =
      unit == 0 ? elapsed_seconds - remainder : elapsed_seconds / step;
  return internal::TimeAgoText(count, unit);
}

}  // namespace roo_locale
