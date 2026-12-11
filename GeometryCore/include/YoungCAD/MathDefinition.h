#pragma once

#include <cmath>

namespace youngcad
{
    constexpr double PI = 3.14159265358979323846;
    constexpr double DEG2RAD = PI / 180.0;
    constexpr double RAD2DEG = 180.0 / PI;
    constexpr double E = 2.71828182845904523536;
    constexpr double LN2 = 0.69314718055994530942;
    constexpr double PI2 = PI * 2;
    constexpr double PI_2 = PI / 2;
    constexpr double PI_4 = PI / 4;

    // conversion functions
    constexpr double deg2rad(double degrees)
    {
        return degrees * DEG2RAD;
    }

    constexpr double rad2deg(double radians)
    {
        return radians * RAD2DEG;
    }
     // 归一化角度
    constexpr double normalizeAngle(double angle)
    {
        while (angle < 0) angle += 360.0;
        while (angle >= 360.0) angle -= 360.0;
        return angle;
    }

    // convert angle to radians
    constexpr double angle2rad(double angle)
    {
        return deg2rad(normalizeAngle(angle));
    }
    // convert angle to degrees
    constexpr double angle2deg(double angle)
    {
        return rad2deg(angle2rad(angle));
    }
}