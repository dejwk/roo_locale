#include "roo_locale/time_ago.h"

#include "gtest/gtest.h"

namespace roo_locale {
namespace {

// Verifies that rounding and the next refresh agree across unit boundaries.
TEST(TimeAgo, Transitions) {
  struct Case {
    uint32_t age;
    uint32_t remaining;
    const char* english;
    const char* polish;
  };
  const Case cases[] = {
      {0, 10, "just now", "przed chwilą"},
      {9, 1, "just now", "przed chwilą"},
      {10, 10, "10 seconds ago", "10 sekund temu"},
      {19, 1, "10 seconds ago", "10 sekund temu"},
      {20, 10, "20 seconds ago", "20 sekund temu"},
      {35, 5, "30 seconds ago", "30 sekund temu"},
      {40, 10, "40 seconds ago", "40 sekund temu"},
      {49, 1, "40 seconds ago", "40 sekund temu"},
      {50, 10, "50 seconds ago", "50 sekund temu"},
      {59, 1, "50 seconds ago", "50 sekund temu"},
      {60, 60, "1 minute ago", "1 minutę temu"},
      {119, 1, "1 minute ago", "1 minutę temu"},
      {120, 60, "2 minutes ago", "2 minuty temu"},
      {3599, 1, "59 minutes ago", "59 minut temu"},
      {3600, 3600, "1 hour ago", "1 godzinę temu"},
      {7199, 1, "1 hour ago", "1 godzinę temu"},
      {8100, 2700, "2 hours ago", "2 godziny temu"},
      {86399, 1, "23 hours ago", "23 godziny temu"},
      {86400, 86400, "1 day ago", "1 dzień temu"},
      {172801, 86399, "2 days ago", "2 dni temu"},
  };
  for (const Case& sample : cases) {
    SCOPED_TRACE(sample.age);
    uint32_t remaining = 0;
    EXPECT_EQ(FormatTimeAgo(sample.age, &remaining),
              ROO_LANG == ROO_LANG_pl ? sample.polish : sample.english);
    EXPECT_EQ(remaining, sample.remaining);
  }
}

#if ROO_LANG == ROO_LANG_pl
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
