#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace youngcad
{

using GeometryId = std::string;

struct BoundingBox
{
    double minX = 0.0;
    double minY = 0.0;
    double minZ = 0.0;
    double maxX = 0.0;
    double maxY = 0.0;
    double maxZ = 0.0;

    bool valid() const;
};

struct PreviewMesh
{
    std::vector<double> positions;
    std::vector<uint32_t> indices;
};

struct GeometryObject
{
    GeometryId id;
    std::string name;
    std::string type;
    bool valid = false;
    BoundingBox bounds;
};

struct ExportResult
{
    bool success = false;
    std::string format;
    std::string path;
    std::uint64_t fileSize = 0;
    std::string error;
};

class GeometryDocument
{
public:
    struct Change
    {
        std::uint64_t revision = 0;
        GeometryId objectId;
        bool changed = false;
    };

    GeometryDocument();
    ~GeometryDocument();
    GeometryDocument(const GeometryDocument&) = delete;
    GeometryDocument& operator=(const GeometryDocument&) = delete;

    std::uint64_t revision() const;

    Change createBox(const std::string& name,
                     double x, double y, double z,
                     double width, double depth, double height);

    Change booleanCut(const GeometryId& targetId,
                      const GeometryId& toolId);

    bool remove(const GeometryId& id);
    bool rename(const GeometryId& id, const std::string& name);

    std::vector<GeometryObject> objects() const;
    bool object(const GeometryId& id, GeometryObject& output) const;

    PreviewMesh preview(const GeometryId& id, double deflection = 0.1) const;
    PreviewMesh previewAll(double deflection = 0.1) const;

    ExportResult exportStep(const std::vector<GeometryId>& objectIds,
                            const std::string& path) const;

private:
    struct Impl;
    Impl* m_impl;
};

}
