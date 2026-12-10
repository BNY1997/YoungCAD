#include <gtest/gtest.h>
#include <FwCore/String.h>

using fw::String;

TEST(StringTest, DefaultIsEmpty) {
    EXPECT_TRUE(String{}.empty());
    EXPECT_EQ(String{}.size(), 0u);
}

TEST(StringTest, ConstructFromCharPtr) {
    String s("hello");
    EXPECT_EQ(s.size(), 5u);
    EXPECT_EQ(s, String("hello"));
}

TEST(StringTest, ConstructFromStdString) {
    std::string src = "world";
    String s(src);
    EXPECT_EQ(s.toStdString(), src);
}

TEST(StringTest, ConcatenationOperator) {
    String a("foo"), b("bar");
    EXPECT_EQ(a + b, String("foobar"));
    a += b;
    EXPECT_EQ(a, String("foobar"));
}

TEST(StringTest, StartsWith_EndsWith) {
    String s("Hello, World!");
    EXPECT_TRUE(s.startsWith("Hello"));
    EXPECT_TRUE(s.endsWith("World!"));
    EXPECT_FALSE(s.startsWith("World"));
    EXPECT_FALSE(s.endsWith("Hello"));
}

TEST(StringTest, TrimmedRemovesWhitespace) {
    EXPECT_EQ(String("  hi  ").trimmed(), String("hi"));
    EXPECT_EQ(String("\t\n").trimmed(), String(""));
}

TEST(StringTest, ToLowerToUpper) {
    EXPECT_EQ(String("AbCd").toLower(), String("abcd"));
    EXPECT_EQ(String("AbCd").toUpper(), String("ABCD"));
}

TEST(StringTest, Split) {
    auto parts = String("a,b,c").split(",");
    ASSERT_EQ(parts.size(), 3u);
    EXPECT_EQ(parts[0], String("a"));
    EXPECT_EQ(parts[1], String("b"));
    EXPECT_EQ(parts[2], String("c"));
}

TEST(StringTest, SplitSkipEmpty) {
    auto parts = String("a,,b").split(",", true);
    ASSERT_EQ(parts.size(), 2u);
    EXPECT_EQ(parts[0], String("a"));
    EXPECT_EQ(parts[1], String("b"));
}

TEST(StringTest, Join) {
    std::vector<String> v = {"x", "y", "z"};
    EXPECT_EQ(String::join(v, "-"), String("x-y-z"));
}

TEST(StringTest, Replaced) {
    EXPECT_EQ(String("aabbcc").replaced("bb", "XX"), String("aaXXcc"));
}

TEST(StringTest, Contains) {
    EXPECT_TRUE(String("abcde").contains("bcd"));
    EXPECT_FALSE(String("abcde").contains("xyz"));
}

TEST(StringTest, ToInt) {
    int v;
    EXPECT_TRUE(String("42").toInt(v));
    EXPECT_EQ(v, 42);
    EXPECT_FALSE(String("abc").toInt(v));
    EXPECT_EQ(String("100").toIntOr(-1), 100);
    EXPECT_EQ(String("xyz").toIntOr(-1), -1);
}

TEST(StringTest, FromInt) {
    EXPECT_EQ(String::fromInt(99), String("99"));
    EXPECT_EQ(String::fromInt(-5), String("-5"));
}

TEST(StringTest, Comparison) {
    EXPECT_TRUE(String("a") < String("b"));
    EXPECT_FALSE(String("b") < String("a"));
    EXPECT_NE(String("a"), String("b"));
}
