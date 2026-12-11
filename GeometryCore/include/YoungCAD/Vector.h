#pragma once

#include <cmath>

namespace youngcad
{
    class Vector
    {
    public:
        Vector() noexcept : x_(0), y_(0), z_(0) {}
        Vector(double x, double y, double z) noexcept : x_(x), y_(y), z_(z) {}
        Vector(const Vector&) noexcept = default;
        Vector& operator=(const Vector&) noexcept = default;
        ~Vector() = default;

        // ── Accessors ──────────────────────────────────────────────────────────
        double x() const noexcept { return x_; }
        double y() const noexcept { return y_; }
        double z() const noexcept { return z_; }
        void setX(double v) noexcept { x_ = v; }
        void setY(double v) noexcept { y_ = v; }
        void setZ(double v) noexcept { z_ = v; }

        // ── Binary arithmetic (const, return by value) ─────────────────────────
        Vector operator+(const Vector& rhs) const noexcept
        {
            return Vector(x_ + rhs.x_, y_ + rhs.y_, z_ + rhs.z_);
        }
        Vector operator-(const Vector& rhs) const noexcept
        {
            return Vector(x_ - rhs.x_, y_ - rhs.y_, z_ - rhs.z_);
        }
        Vector operator*(double s) const noexcept
        {
            return Vector(x_ * s, y_ * s, z_ * s);
        }
        Vector operator/(double s) const
        {
            return Vector(x_ / s, y_ / s, z_ / s);
        }
        Vector operator-() const noexcept { return Vector(-x_, -y_, -z_); }

        friend Vector operator*(double s, const Vector& v) noexcept { return v * s; }

        // ── Compound assignment ───────────────────────────────────────────────
        Vector& operator+=(const Vector& rhs) noexcept
        { x_ += rhs.x_; y_ += rhs.y_; z_ += rhs.z_; return *this; }
        Vector& operator-=(const Vector& rhs) noexcept
        { x_ -= rhs.x_; y_ -= rhs.y_; z_ -= rhs.z_; return *this; }
        Vector& operator*=(double s) noexcept
        { x_ *= s; y_ *= s; z_ *= s; return *this; }
        Vector& operator/=(double s)
        { x_ /= s; y_ /= s; z_ /= s; return *this; }

        // ── Comparison ────────────────────────────────────────────────────────
        bool operator==(const Vector& rhs) const noexcept
        {
            constexpr double tol = 1e-10;
            return std::abs(x_ - rhs.x_) <= tol &&
                   std::abs(y_ - rhs.y_) <= tol &&
                   std::abs(z_ - rhs.z_) <= tol;
        }
        bool operator!=(const Vector& rhs) const noexcept { return !(*this == rhs); }

        // ── Products ──────────────────────────────────────────────────────────
        double dot(const Vector& rhs) const noexcept
        {
            return x_ * rhs.x_ + y_ * rhs.y_ + z_ * rhs.z_;
        }
        Vector cross(const Vector& rhs) const noexcept
        {
            return Vector(y_ * rhs.z_ - z_ * rhs.y_,
                          z_ * rhs.x_ - x_ * rhs.z_,
                          x_ * rhs.y_ - y_ * rhs.x_);
        }

        // ── Magnitude ─────────────────────────────────────────────────────────
        double magnitudeSquared() const noexcept { return dot(*this); }
        double magnitude() const noexcept { return std::sqrt(magnitudeSquared()); }

        // ── Normalization ─────────────────────────────────────────────────────
        /// Normalize this vector in-place; returns *this.
        Vector& normalize() noexcept
        {
            const double m = magnitude();
            if (m > 0.0) { x_ /= m; y_ /= m; z_ /= m; }
            return *this;
        }
        /// Return a normalised copy (zero vector if magnitude is zero).
        Vector normalized() const noexcept
        {
            const double m = magnitude();
            if (m > 0.0) return Vector(x_ / m, y_ / m, z_ / m);
            return Vector();
        }

        // ── Angle & classification ────────────────────────────────────────────
        double angle(const Vector& other) const noexcept
        {
            const double mags = magnitude() * other.magnitude();
            if (mags < 1e-15) return 0.0;
            const double c = dot(other) / mags;
            return std::acos(c < -1.0 ? -1.0 : (c > 1.0 ? 1.0 : c));
        }
        bool isZero(double tol = 1e-10) const noexcept
        {
            return magnitudeSquared() <= tol * tol;
        }
        bool isParallelTo(const Vector& other, double tol = 1e-9) const noexcept
        {
            const double mags = magnitude() * other.magnitude();
            if (mags < 1e-15) return true;
            return cross(other).magnitude() / mags <= tol;
        }
        bool isPerpendicularTo(const Vector& other, double tol = 1e-9) const noexcept
        {
            const double mags = magnitude() * other.magnitude();
            if (mags < 1e-15) return false;
            return std::abs(dot(other) / mags) <= tol;
        }

        // ── Projection helpers ────────────────────────────────────────────────
        /// Signed scalar projection of *this onto dir.
        double projectionLength(const Vector& dir) const noexcept
        {
            const double m = dir.magnitude();
            return (m < 1e-15) ? 0.0 : dot(dir) / m;
        }
        /// Vector projection of *this onto dir.
        Vector projectOnto(const Vector& dir) const noexcept
        {
            const double sq = dir.magnitudeSquared();
            if (sq < 1e-30) return Vector();
            return dir * (dot(dir) / sq);
        }
        /// Component of *this perpendicular to dir.
        Vector perpendicularTo(const Vector& dir) const noexcept
        {
            return *this - projectOnto(dir);
        }
        /// Project *this onto a plane with the given normal.
        Vector projectOntoPlane(const Vector& normal) const noexcept
        {
            return perpendicularTo(normal);
        }

        // ── Legacy named helpers (backward compat) ────────────────────────────
        Vector unit() const noexcept { return normalized(); }
        Vector& multiply(double s) noexcept { return *this *= s; }
        Vector& divide(double s)             { return *this /= s; }
        Vector getMultiply(double s) const noexcept { return *this * s; }
        Vector getDivide(double s)   const          { return *this / s; }

    private:
        double x_, y_, z_;
    };
}