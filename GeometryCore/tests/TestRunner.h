#pragma once
// TestRunner.h -- minimal zero-dependency unit test framework.
// Usage:
//   TEST_CASE("my test") { REQUIRE(1 == 1); REQUIRE_NEAR(3.14, M_PI, 0.01); }
//   TEST_MAIN()

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <cmath>
#include <stdexcept>

namespace test_runner {

struct Case {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<Case>& cases() {
    static std::vector<Case> c;
    return c;
}

struct Reg {
    Reg(const char* name, std::function<void()> fn)
    { cases().push_back({name, fn}); }
};

inline int run()
{
    int passed = 0, failed = 0;
    for (auto& c : cases()) {
        try {
            c.fn();
            std::cout << "[PASS] " << c.name << "\n";
            ++passed;
        } catch (std::exception& e) {
            std::cout << "[FAIL] " << c.name << " -- " << e.what() << "\n";
            ++failed;
        }
    }
    std::cout << "\n" << (passed + failed) << " tests: "
              << passed << " passed, " << failed << " failed\n";
    return failed > 0 ? 1 : 0;
}

} // namespace test_runner

#define _TC_IMPL2(line, name) \
    static void _tc_##line(); \
    static ::test_runner::Reg _reg_##line(name, _tc_##line); \
    static void _tc_##line()

#define _TC_IMPL(line, name) _TC_IMPL2(line, name)

#define TEST_CASE(name) _TC_IMPL(__LINE__, name)

#define REQUIRE(expr) \
    do { if (!(expr)) \
        throw std::runtime_error("REQUIRE(" #expr ") at line " + std::to_string(__LINE__)); \
    } while(0)

#define REQUIRE_NEAR(a, b, tol) \
    do { \
        double _va = static_cast<double>(a), _vb = static_cast<double>(b), _t = static_cast<double>(tol); \
        if (std::abs(_va - _vb) > _t) \
            throw std::runtime_error( \
                std::string("REQUIRE_NEAR: |") + std::to_string(_va) + \
                " - " + std::to_string(_vb) + "| > " + std::to_string(_t) + \
                " at line " + std::to_string(__LINE__)); \
    } while(0)

#define REQUIRE_THROWS(expr) \
    do { bool _threw = false; \
         try { (expr); } catch(...) { _threw = true; } \
         if (!_threw) throw std::runtime_error("REQUIRE_THROWS: no exception for: " #expr); \
    } while(0)

#define TEST_MAIN() \
    int main() { return ::test_runner::run(); }
