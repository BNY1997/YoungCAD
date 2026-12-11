#pragma once

#include <memory>
#include <string>

namespace youngcad
{
    // Abstract base for all geometric objects in the YoungCAD geometry library.
    // Note: distinct from the GeometryObject struct in GeometryCore.h (document layer).
    class IGeometry
    {
    public:
        virtual ~IGeometry() = default;
        virtual std::string typeName() const = 0;
        virtual std::unique_ptr<IGeometry> clone() const = 0;
    };
}