#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "core/List.h"
#include "core/PasswordHasher.h"
#include "core/StudentId.h"
#include "core/TextParser.h"
#include "core/Time.h"
#include "services/QuietHours.h"

TEST_CASE("List grows, inserts, removes and checks its bounds")
{
    List<int> list;
    for (int i = 0; i < 100; i++)
    {
        list.add(i);
    }
    CHECK(list.count() == 100);
    list.insertAt(0, -1);
    CHECK(list[0] == -1);
    CHECK(list[100] == 99);
    list.removeAt(0);
    CHECK(list.indexOf(42) == 42);
    CHECK(list.removeItem(42));
    CHECK_FALSE(list.contains(42));
    CHECK_THROWS_AS(list[99], AppException);
    CHECK_THROWS_AS(list[-1], AppException);
}

TEST_CASE("Copies of a List are independent")
{
    List<std::string> first;
    first.add("a");
    List<std::string> second = first;
    second.add("b");
    CHECK(first.count() == 1);
    CHECK(second.count() == 2);
}

TEST_CASE("Student IDs are checked and lower-cased")
{
    CHECK(StudentId("CS26-1042").getValue() == "cs26-1042");
    CHECK(StudentId("20231234").getValue() == "20231234");
    CHECK_THROWS_AS(StudentId("abc"), ValidationException);
    CHECK_THROWS_AS(StudentId("letters"), ValidationException);
    CHECK_THROWS_AS(StudentId("-cs26"), ValidationException);
    CHECK_THROWS_AS(StudentId("cs--26"), ValidationException);
    CHECK_THROWS_AS(StudentId("cs26 1042"), ValidationException);
    CHECK_THROWS_AS(StudentId("cs26-1042-long"), ValidationException);
}

TEST_CASE("Passwords are salted and verified")
{
    std::string first = PasswordHasher::hash("correct horse");
    std::string second = PasswordHasher::hash("correct horse");
    CHECK(first != second);
    CHECK(PasswordHasher::isStrong(first));
    CHECK(PasswordHasher::verify(first, "correct horse"));
    CHECK_FALSE(PasswordHasher::verify(first, "wrong horse"));
    CHECK_FALSE(PasswordHasher::needsRehash(first));
}

TEST_CASE("Hashtags and mentions are found in text")
{
    List<std::string> tags;
    TextParser::extractTags("Quiz tips #algorithms and #Study, thanks @sara_m", tags);
    CHECK(tags.count() == 2);
    List<std::string> names;
    TextParser::extractMentions("Quiz tips #algorithms, thanks @sara_m", names);
    CHECK(names.count() == 1);
}

TEST_CASE("Previews drop formatting marks but keep the words")
{
    CHECK(TextParser::withoutMarks("I am *not* here :joy: #study") == "I am not here #study");
    CHECK(TextParser::withoutMarks("Meet at 10:30:45, 2*3*4") == "Meet at 10:30:45, 2*3*4");
    CHECK(TextParser::withoutMarks("*open") == "*open");
}

TEST_CASE("Dates are parsed strictly")
{
    Time result;
    CHECK(Time::parse("2026-02-28", "09:30", result));
    CHECK(result.toClockString() == "09:30");
    CHECK_FALSE(Time::parse("2026-02-30", "09:30", result));
    CHECK_FALSE(Time::parse("2026-2-3", "09:30", result));
    CHECK_FALSE(Time::parse("2026-02-28", "24:00", result));
}

TEST_CASE("Day numbers change at local midnight")
{
    Time late;
    Time early;
    REQUIRE(Time::parse("2026-05-10", "23:59", late));
    REQUIRE(Time::parse("2026-05-11", "00:00", early));
    CHECK(early.dayNumber() - late.dayNumber() == 1);
}

TEST_CASE("Quiet hours can cross midnight")
{
    Time night;
    Time noon;
    REQUIRE(Time::parse("2026-05-10", "02:00", night));
    REQUIRE(Time::parse("2026-05-10", "12:00", noon));
    QuietHours quiet(22, 7);
    CHECK(quiet.contains(night));
    CHECK_FALSE(quiet.contains(noon));
}
