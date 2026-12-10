#include <gtest/gtest.h>
#include <FwCore/Uuid.h>
#include <unordered_set>

using fw::Uuid;
using fw::String;

TEST(UuidTest, DefaultIsNull) {
    EXPECT_TRUE(Uuid{}.isNull());
}

TEST(UuidTest, GenerateIsNotNull) {
    EXPECT_FALSE(Uuid::generate().isNull());
}

TEST(UuidTest, GenerateUnique) {
    std::unordered_set<std::string> seen;
    for (int i = 0; i < 100; ++i) {
        auto s = Uuid::generate().toString().toStdString();
        EXPECT_TRUE(seen.insert(s).second) << "Duplicate UUID: " << s;
    }
}

TEST(UuidTest, ToStringFormat) {
    auto s = Uuid::generate().toString();
    // "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx"
    EXPECT_EQ(s.size(), 36u);
    EXPECT_EQ(s.at(8),  '-');
    EXPECT_EQ(s.at(13), '-');
    EXPECT_EQ(s.at(18), '-');
    EXPECT_EQ(s.at(23), '-');
}

TEST(UuidTest, RoundTrip) {
    Uuid original = Uuid::generate();
    String str    = original.toString();
    Uuid parsed   = Uuid::fromString(str);
    EXPECT_EQ(original, parsed);
}

TEST(UuidTest, NullRoundTrip) {
    Uuid n = Uuid::null();
    EXPECT_TRUE(n.isNull());
    Uuid parsed = Uuid::fromString(n.toString());
    EXPECT_TRUE(parsed.isNull());
}

TEST(UuidTest, Equality) {
    Uuid a = Uuid::generate();
    Uuid b = a;
    EXPECT_EQ(a, b);
    EXPECT_NE(a, Uuid::generate());
}

TEST(UuidTest, HashWorks) {
    std::unordered_set<Uuid> set;
    set.insert(Uuid::generate());
    EXPECT_EQ(set.size(), 1u);
}
