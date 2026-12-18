#include "roo_locale/time_ago.h"

#include "gtest/gtest.h"

namespace roo_locale {
namespace {

// Verifies the configured language, including word order and singular forms.
TEST(TimeAgo, LocalizedLabels) {
  const uint32_t ages[] = {0, 10, 40, 60, 120, 3600, 7200, 86400, 172800};
  const char* expected[] = {
#if ROO_LANG == ROO_LANG_pl
      "przed chwilą",  "10 sekund temu", "40 sekund temu", "1 minutę temu",
      "2 minuty temu", "1 godzinę temu", "2 godziny temu", "1 dzień temu",
      "2 dni temu"
#elif ROO_LANG == ROO_LANG_fr
      "à l’instant",        "il y a 10 secondes",
      "il y a 40 secondes", "il y a 1 minute",
      "il y a 2 minutes",   "il y a 1 heure",
      "il y a 2 heures",    "il y a 1 jour",
      "il y a 2 jours"
#elif ROO_LANG == ROO_LANG_es || ROO_LANG == ROO_LANG_es_ES
      "ahora mismo",    "hace 10 segundos", "hace 40 segundos", "hace 1 minuto",
      "hace 2 minutos", "hace 1 hora",      "hace 2 horas",     "hace 1 día",
      "hace 2 días"
#elif ROO_LANG == ROO_LANG_it
      "poco fa",     "10 secondi fa", "40 secondi fa", "1 minuto fa",
      "2 minuti fa", "1 ora fa",      "2 ore fa",      "1 giorno fa",
      "2 giorni fa"
#elif ROO_LANG == ROO_LANG_de
      "gerade eben",   "vor 10 Sekunden", "vor 40 Sekunden", "vor 1 Minute",
      "vor 2 Minuten", "vor 1 Stunde",    "vor 2 Stunden",   "vor 1 Tag",
      "vor 2 Tagen"
#elif ROO_LANG == ROO_LANG_ru
      "только что",     "10 секунд назад", "40 секунд назад", "1 минуту назад",
      "2 минуты назад", "1 час назад",     "2 часа назад",    "1 день назад",
      "2 дня назад"
#elif ROO_LANG == ROO_LANG_zh || ROO_LANG == ROO_LANG_zh_Hans
      "刚刚",    "10秒前",  "40秒前", "1分钟前", "2分钟前",
      "1小时前", "2小时前", "1天前",  "2天前"
#elif ROO_LANG == ROO_LANG_hi
      "अभी-अभी",   "10 सेकंड पहले", "40 सेकंड पहले", "1 मिनट पहले", "2 मिनट पहले",
      "1 घंटा पहले", "2 घंटे पहले",   "1 दिन पहले",  "2 दिन पहले"
#elif ROO_LANG == ROO_LANG_ar
      "الآن",     "قبل ١٠ ثوانٍ", "قبل ٤٠ ثانية", "قبل دقيقة", "قبل دقيقتين",
      "قبل ساعة", "قبل ساعتين",  "قبل يوم",      "قبل يومين"
#else
      "just now",      "10 seconds ago", "40 seconds ago", "1 minute ago",
      "2 minutes ago", "1 hour ago",     "2 hours ago",    "1 day ago",
      "2 days ago"
#endif
  };
  static_assert(
      sizeof(ages) / sizeof(ages[0]) == sizeof(expected) / sizeof(expected[0]),
      "Missing label");
  for (size_t i = 0; i < sizeof(ages) / sizeof(ages[0]); ++i) {
    EXPECT_EQ(FormatTimeAgo(ages[i]), expected[i]) << ages[i];
  }
}

// Verifies that rounding and the next refresh agree across unit boundaries.
TEST(TimeAgo, Transitions) {
  struct Case {
    uint32_t age;
    uint32_t rounded;
    uint32_t next;
  };
  const Case cases[] = {
      {0, 0, 10},
      {9, 0, 10},
      {10, 10, 20},
      {19, 10, 20},
      {20, 20, 30},
      {35, 30, 40},
      {40, 40, 50},
      {49, 40, 50},
      {50, 50, 60},
      {59, 50, 60},
      {60, 60, 120},
      {119, 60, 120},
      {120, 120, 180},
      {3599, 3540, 3600},
      {3600, 3600, 7200},
      {7199, 3600, 7200},
      {8100, 7200, 10800},
      {86399, 82800, 86400},
      {86400, 86400, 172800},
      {172801, 172800, 259200},
  };
  for (const Case& sample : cases) {
    SCOPED_TRACE(sample.age);
    uint32_t remaining = 0;
    const std::string label = FormatTimeAgo(sample.age, &remaining);
    EXPECT_EQ(label, FormatTimeAgo(sample.rounded));
    EXPECT_NE(label, FormatTimeAgo(sample.next));
    EXPECT_EQ(remaining, sample.next - sample.age);
  }
}

#if ROO_LANG == ROO_LANG_ru
// Verifies Russian singular, few and many forms around teen endings.
TEST(TimeAgo, RussianPluralForms) {
  EXPECT_EQ(FormatTimeAgo(11 * 60), "11 минут назад");
  EXPECT_EQ(FormatTimeAgo(21 * 60), "21 минуту назад");
  EXPECT_EQ(FormatTimeAgo(22 * 3600), "22 часа назад");
  EXPECT_EQ(FormatTimeAgo(25 * 86400), "25 дней назад");
  EXPECT_EQ(FormatTimeAgo(111 * 86400), "111 дней назад");
  EXPECT_EQ(FormatTimeAgo(121 * 86400), "121 день назад");
}
#elif ROO_LANG == ROO_LANG_ar
// Verifies the Arabic numeral and noun forms above two.
TEST(TimeAgo, ArabicPluralForms) {
  EXPECT_EQ(FormatTimeAgo(3 * 60), "قبل ٣ دقائق");
  EXPECT_EQ(FormatTimeAgo(10 * 3600), "قبل ١٠ ساعات");
  EXPECT_EQ(FormatTimeAgo(11 * 3600), "قبل ١١ ساعة");
  EXPECT_EQ(FormatTimeAgo(25 * 86400), "قبل ٢٥ يومًا");
  EXPECT_EQ(FormatTimeAgo(100 * 86400), "قبل ١٠٠ يوم");
  EXPECT_EQ(FormatTimeAgo(103 * 86400), "قبل ١٠٣ أيام");
}
#elif ROO_LANG == ROO_LANG_pl
// Verifies the teen exception and non-singular counts ending in one.
TEST(TimeAgo, PolishPluralForms) {
  EXPECT_EQ(FormatTimeAgo(5 * 60), "5 minut temu");
  EXPECT_EQ(FormatTimeAgo(12 * 60), "12 minut temu");
  EXPECT_EQ(FormatTimeAgo(14 * 60), "14 minut temu");
  EXPECT_EQ(FormatTimeAgo(21 * 60), "21 minut temu");
  EXPECT_EQ(FormatTimeAgo(22 * 60), "22 minuty temu");
  EXPECT_EQ(FormatTimeAgo(24 * 60), "24 minuty temu");
  EXPECT_EQ(FormatTimeAgo(13 * 3600), "13 godzin temu");
  EXPECT_EQ(FormatTimeAgo(22 * 3600), "22 godziny temu");
}
#endif

}  // namespace
}  // namespace roo_locale
