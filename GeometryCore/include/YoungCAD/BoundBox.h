#pragma once

#include <cmath>
#include <algorithm>
#include "Point.h"

namespace youngcad
{
    // Axis-aligned bounding box.
    class BoundBox
    {
    public:
        BoundBox() noexcept : valid_(false) {}

        BoundBox(const Point& minPt, const Point& maxPt) noexcept
            : min_(minPt), max_(maxPt), valid_(true) {}

        // ── Validity ──────────────────────────────────────────────────────────
        bool isValid() const noexcept { return valid_; }

        // ── Accessors ─────────────────────────────────────────────────────────
        const Point& minPt() const noexcept { return min_; }
        const Point& maxPt() const noexcept { return max_; }

        Point center() const noexcept
        {
            return Point((min_.x()+max_.x())*0.5,
                         (min_.y()+max_.y())*0.5,
                         (min_.z()+max_.z())*0.5);
        }

        double sizeX() const noexcept { return valid_ ? max_.x() - min_.x() : 0.0; }
        double sizeY() const noexcept { return valid_ ? max_.y() - min_.y() : 0.0; }
        double sizeZ() const noexcept { return valid_ ? max_.z() - min_.z() : 0.0; }

        // ── Expansion ─────────────────────────────────────────────────────────
        void expand(const Point& pt) noexcept
        {
            if (!valid_) { min_ = max_ = pt; valid_ = true; return; }
            min_.setX(std::min(min_.x(), pt.x()));
            min_.setY(std::min(min_.y(), pt.y()));
            min_.setZ(std::min(min_.z(), pt.z()));
            max_.setX(std::max(max_.x(), pt.x()));
            max_.setY(std::max(max_.y(), pt.y()));
            max_.setZ(std::max(max_.z(), pt.z()));
        }
        void expand(const BoundBox& other) noexcept
        {
            if (!other.valid_) return;
            expand(other.min_);
            expand(other.max_);
        }

        // ── Queries ───────────────────────────────────────────────────────────
        bool contains(const Point& pt, double tol = 0.0) const noexcept
        {
            if (!valid_) return false;
            return pt.x() >= min_.x()-tol && pt.x() <= max_.x()+tol &&
                   pt.y() >= min_.y()-tol && pt.y() <= max_.y()+tol &&
                   pt.z() >= min_.z()-tol && pt.z() <= max_.z()+tol;
        }
        bool overlaps(const BoundBox& other) const noexcept
        {
            if (!valid_ || !other.valid_) return false;
            return max_.x() >= other.min_.x() && min_.x() <= other.max_.x() &&
                   max_.y() >= other.min_.y() && min_.y() <= other.max_.y() &&
                   max_.z() >= other.min_.z() && min_.z() <= other.max_.z();
        }

        BoundBox merged(const BoundBox& other) const noexcept
        {
            BoundBox r(*this);
            r.expand(other);
            return r;
        }

    private:
        Point min_, max_;
        bool  valid_;
    };
}
