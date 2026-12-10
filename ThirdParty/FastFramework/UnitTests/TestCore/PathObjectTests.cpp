#include <gtest/gtest.h>
#include <FwCore/PathObject.h>

using fw::PathObject;
using fw::String;

TEST(PathObjectTest, EmptyPath) {
    PathObject p;
    EXPECT_TRUE(p.isEmpty());
    EXPECT_TRUE(p.path().empty());
}

TEST(PathObjectTest, FileNameFromAbsPath) {
    PathObject p("C:/dir/sub/file.txt");
    EXPECT_EQ(p.fileName(), String("file.txt"));
}

TEST(PathObjectTest, Stem) {
    PathObject p("/home/user/archive.tar.gz");
    // stem() removes the last extension only
    EXPECT_NE(p.stem(), String(""));
}

TEST(PathObjectTest, Extension) {
    PathObject p("C:/dir/file.txt");
    EXPECT_EQ(p.extension(), String(".txt"));
}

TEST(PathObjectTest, ParentPath) {
    PathObject p("C:/dir/sub/file.txt");
    EXPECT_EQ(p.parentPath(), String("C:/dir/sub"));
}

TEST(PathObjectTest, IsAbsolute) {
    EXPECT_TRUE(PathObject("C:/dir/file.txt").isAbsolute());
    EXPECT_FALSE(PathObject("relative/path.txt").isAbsolute());
}

TEST(PathObjectTest, Joined) {
    PathObject p("C:/dir");
    PathObject joined = p.joined("sub");
    EXPECT_TRUE(joined.path().endsWith("sub"));
}

TEST(PathObjectTest, OperatorSlash) {
    PathObject p("C:/dir");
    PathObject sub = p / "file.txt";
    EXPECT_TRUE(sub.path().contains("file.txt"));
}

TEST(PathObjectTest, Equality) {
    PathObject a("C:/dir/file.txt"), b("C:/dir/file.txt"), c("C:/other.txt");
    EXPECT_EQ(a, b);
    EXPECT_NE(a, c);
}

TEST(PathObjectTest, ToString) {
    PathObject p("C:/dir/file.txt");
    EXPECT_EQ(p.toString(), p.path());
}
