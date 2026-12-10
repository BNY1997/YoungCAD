#include <gtest/gtest.h>
#include <FwCore/DynamicCreate.h>
#include <FwCore/Object.h>

using fw::Object;
using fw::String;
using fw::DynamicCreatorFactory;

// ── Test classes ──────────────────────────────────────────────────────────────

class TestAnimalBase : public Object {
public:
    virtual String sound() const = 0;
};

class TestDog : public TestAnimalBase {
public:
    FW_DECLARE_CLASS(TestDog)
    String sound() const override { return "Woof"; }
};

class TestCat : public TestAnimalBase {
public:
    FW_DECLARE_CLASS(TestCat)
    String sound() const override { return "Meow"; }
};

// Register in the test translation unit.
FW_REGISTER_DYNAMIC_CLASS(TestDog);
FW_REGISTER_DYNAMIC_CLASS(TestCat);

// ── Tests ─────────────────────────────────────────────────────────────────────

TEST(DynamicCreateTest, RegisteredClassNameCorrect) {
    EXPECT_EQ(TestDog::staticClassName(), String("TestDog"));
    EXPECT_EQ(TestCat::staticClassName(), String("TestCat"));
}

TEST(DynamicCreateTest, CreateRegisteredClass) {
    std::unique_ptr<Object> dog(Object::dynamicCreate("TestDog"));
    ASSERT_NE(dog, nullptr);
    EXPECT_EQ(dog->className(), String("TestDog"));
}

TEST(DynamicCreateTest, CreateReturnsCorrectType) {
    std::unique_ptr<Object> cat(Object::dynamicCreate("TestCat"));
    ASSERT_NE(cat, nullptr);
    auto* typed = cat->as<TestAnimalBase>();
    ASSERT_NE(typed, nullptr);
    EXPECT_EQ(typed->sound(), String("Meow"));
}

TEST(DynamicCreateTest, UnknownClassReturnsNull) {
    EXPECT_EQ(Object::dynamicCreate("NonExistentClass"), nullptr);
}

TEST(DynamicCreateTest, IsRegistered) {
    EXPECT_TRUE(DynamicCreatorFactory::instance().isRegistered("TestDog"));
    EXPECT_FALSE(DynamicCreatorFactory::instance().isRegistered("Ghost"));
}

TEST(DynamicCreateTest, MultipleInstancesAreIndependent) {
    std::unique_ptr<Object> a(Object::dynamicCreate("TestDog"));
    std::unique_ptr<Object> b(Object::dynamicCreate("TestDog"));
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    EXPECT_NE(a.get(), b.get());
}
