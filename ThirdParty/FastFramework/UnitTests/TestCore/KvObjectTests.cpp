#include <gtest/gtest.h>
#include <FwCore/KvObject.h>

using fw::KvObject;
using fw::String;

TEST(KvObjectTest, DefaultEmpty) {
    KvObject kv;
    EXPECT_TRUE(kv.empty());
    EXPECT_EQ(kv.size(), 0u);
}

TEST(KvObjectTest, SetAndGet) {
    KvObject kv;
    kv.setValue("name", "Alice");
    EXPECT_EQ(kv.getValue("name"), String("Alice"));
}

TEST(KvObjectTest, HasKey) {
    KvObject kv;
    kv.setValue("x", "1");
    EXPECT_TRUE(kv.hasKey("x"));
    EXPECT_FALSE(kv.hasKey("y"));
}

TEST(KvObjectTest, DefaultOnMissing) {
    KvObject kv;
    EXPECT_EQ(kv.getValue("missing", "default"), String("default"));
    EXPECT_TRUE(kv.getValue("missing").empty());
}

TEST(KvObjectTest, OverwriteValue) {
    KvObject kv;
    kv.setValue("k", "v1");
    kv.setValue("k", "v2");
    EXPECT_EQ(kv.getValue("k"), String("v2"));
    EXPECT_EQ(kv.size(), 1u);
}

TEST(KvObjectTest, RemoveKey) {
    KvObject kv;
    kv.setValue("a", "1");
    kv.setValue("b", "2");
    kv.removeKey("a");
    EXPECT_FALSE(kv.hasKey("a"));
    EXPECT_EQ(kv.size(), 1u);
}

TEST(KvObjectTest, Keys) {
    KvObject kv;
    kv.setValue("x", "1");
    kv.setValue("y", "2");
    auto keys = kv.keys();
    ASSERT_EQ(keys.size(), 2u);
}

TEST(KvObjectTest, Clear) {
    KvObject kv;
    kv.setValue("k", "v");
    kv.clear();
    EXPECT_TRUE(kv.empty());
}

TEST(KvObjectTest, CopyConstructor) {
    KvObject a;
    a.setValue("key", "val");
    KvObject b(a);
    EXPECT_EQ(b.getValue("key"), String("val"));
    b.setValue("key", "changed");
    EXPECT_EQ(a.getValue("key"), String("val")); // original unchanged
}
