#include "YoungCAD/GeometryCore.h"

#include <BRepBndLib.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepAlgoAPI_Cut.hxx>
#include <BRepCheck_Analyzer.hxx>
#include <Bnd_Box.hxx>
#include <BRep_Tool.hxx>
#include <BRep_Builder.hxx>
#include <Poly_Triangulation.hxx>
#include <STEPControl_Writer.hxx>
#include <Interface_Static.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <TopoDS_Face.hxx>
#include <TopLoc_Location.hxx>
#include <TopoDS_Compound.hxx>
#include <gp_Pnt.hxx>
#include <gp_Trsf.hxx>

#include <filesystem>
#include <map>
#include <sstream>

namespace youngcad
{
namespace
{
std::string nextId(std::uint64_t sequence)
{
    std::ostringstream stream;
    stream << "g" << sequence;
    return stream.str();
}

BoundingBox boundsOf(const TopoDS_Shape& shape)
{
    BoundingBox result;
    if (shape.IsNull())
        return result;

    Bnd_Box box;
    BRepBndLib::Add(shape, box);
    if (box.IsVoid())
        return result;

    double xMin = 0.0, yMin = 0.0, zMin = 0.0;
    double xMax = 0.0, yMax = 0.0, zMax = 0.0;
    box.Get(xMin, yMin, zMin, xMax, yMax, zMax);
    result = { xMin, yMin, zMin, xMax, yMax, zMax };
    return result;
}

bool shapeValid(const TopoDS_Shape& shape)
{
    return !shape.IsNull() && BRepCheck_Analyzer(shape).IsValid();
}

void appendMesh(const TopoDS_Shape& shape, double deflection, PreviewMesh& mesh)
{
    BRepMesh_IncrementalMesh mesher(shape, deflection);
    TopExp_Explorer faceExplorer(shape, TopAbs_FACE);

    while (faceExplorer.More())
    {
        const TopoDS_Face face = TopoDS::Face(faceExplorer.Current());
        TopLoc_Location location;
        Handle(Poly_Triangulation) triangulation =
            BRep_Tool::Triangulation(face, location);

        if (!triangulation.IsNull())
        {
            const gp_Trsf transform = location.Transformation();
            const bool reversed = face.Orientation() == TopAbs_REVERSED;
            const std::uint32_t offset =
                static_cast<std::uint32_t>(mesh.positions.size() / 3);

            for (Standard_Integer index = 1;
                 index <= triangulation->NbNodes();
                 ++index)
            {
                gp_Pnt point = triangulation->Node(index).Transformed(transform);
                mesh.positions.push_back(point.X());
                mesh.positions.push_back(point.Y());
                mesh.positions.push_back(point.Z());
            }

            for (Standard_Integer index = 1;
                 index <= triangulation->NbTriangles();
                 ++index)
            {
                Standard_Integer first = 0;
                Standard_Integer second = 0;
                Standard_Integer third = 0;
                triangulation->Triangle(index).Get(first, second, third);
                if (reversed)
                    std::swap(second, third);

                mesh.indices.push_back(offset + static_cast<std::uint32_t>(first - 1));
                mesh.indices.push_back(offset + static_cast<std::uint32_t>(second - 1));
                mesh.indices.push_back(offset + static_cast<std::uint32_t>(third - 1));
            }
        }

        faceExplorer.Next();
    }
}
}

bool BoundingBox::valid() const
{
    return maxX >= minX && maxY >= minY && maxZ >= minZ;
}

struct GeometryDocument::Impl
{
    std::uint64_t revision = 0;
    std::uint64_t nextSequence = 1;
    struct StoredObject
    {
        GeometryObject publicObject;
        TopoDS_Shape shape;
    };
    std::map<GeometryId, StoredObject> objects;
};

GeometryDocument::GeometryDocument()
    : m_impl(new Impl())
{
}

GeometryDocument::~GeometryDocument()
{
    delete m_impl;
}

std::uint64_t GeometryDocument::revision() const
{
    return m_impl->revision;
}

GeometryDocument::Change GeometryDocument::createBox(
    const std::string& name,
    double x, double y, double z,
    double width, double depth, double height)
{
    TopoDS_Shape shape =
        BRepPrimAPI_MakeBox(gp_Pnt(x, y, z), width, depth, height).Shape();

    if (!shapeValid(shape))
        return { m_impl->revision, "", false };

    const GeometryId id = nextId(m_impl->nextSequence++);
    Impl::StoredObject stored;
    stored.shape = shape;
    stored.publicObject = {
        id, name, "box", true, boundsOf(shape)
    };
    m_impl->objects.emplace(id, stored);
    ++m_impl->revision;
    return { m_impl->revision, id, true };
}

GeometryDocument::Change GeometryDocument::booleanCut(
    const GeometryId& targetId,
    const GeometryId& toolId)
{
    const auto target = m_impl->objects.find(targetId);
    const auto tool = m_impl->objects.find(toolId);
    if (target == m_impl->objects.end() || tool == m_impl->objects.end())
        return { m_impl->revision, "", false };

    BRepAlgoAPI_Cut operation(target->second.shape, tool->second.shape);
    operation.Build();
    if (!operation.IsDone())
        return { m_impl->revision, "", false };

    TopoDS_Shape result = operation.Shape();
    if (!shapeValid(result))
        return { m_impl->revision, "", false };

    target->second.shape = result;
    target->second.publicObject.valid = true;
    target->second.publicObject.type = "boolean_cut";
    target->second.publicObject.bounds = boundsOf(result);
    ++m_impl->revision;
    return { m_impl->revision, targetId, true };
}

bool GeometryDocument::remove(const GeometryId& id)
{
    const auto removed = m_impl->objects.erase(id);
    if (removed == 0)
        return false;
    ++m_impl->revision;
    return true;
}

bool GeometryDocument::rename(const GeometryId& id, const std::string& name)
{
    const auto object = m_impl->objects.find(id);
    if (object == m_impl->objects.end())
        return false;
    object->second.publicObject.name = name;
    ++m_impl->revision;
    return true;
}

std::vector<GeometryObject> GeometryDocument::objects() const
{
    std::vector<GeometryObject> result;
    result.reserve(m_impl->objects.size());
    for (const auto& entry : m_impl->objects)
        result.push_back(entry.second.publicObject);
    return result;
}

bool GeometryDocument::object(const GeometryId& id, GeometryObject& output) const
{
    const auto entry = m_impl->objects.find(id);
    if (entry == m_impl->objects.end())
        return false;
    output = entry->second.publicObject;
    return true;
}

PreviewMesh GeometryDocument::preview(const GeometryId& id, double deflection) const
{
    PreviewMesh mesh;
    const auto entry = m_impl->objects.find(id);
    if (entry != m_impl->objects.end())
        appendMesh(entry->second.shape, deflection, mesh);
    return mesh;
}

PreviewMesh GeometryDocument::previewAll(double deflection) const
{
    PreviewMesh mesh;
    for (const auto& entry : m_impl->objects)
        appendMesh(entry.second.shape, deflection, mesh);
    return mesh;
}

ExportResult GeometryDocument::exportStep(
    const std::vector<GeometryId>& objectIds,
    const std::string& path) const
{
    ExportResult result;
    result.format = "step_ap242";
    result.path = path;

    TopoDS_Compound compound;
    BRep_Builder builder;
    builder.MakeCompound(compound);

    bool added = false;
    if (objectIds.empty())
    {
        for (const auto& entry : m_impl->objects)
        {
            builder.Add(compound, entry.second.shape);
            added = true;
        }
    }
    else
    {
        for (const auto& id : objectIds)
        {
            const auto entry = m_impl->objects.find(id);
            if (entry == m_impl->objects.end())
                continue;
            builder.Add(compound, entry->second.shape);
            added = true;
        }
    }

    if (!added)
    {
        result.error = "No matching geometry objects";
        return result;
    }

    STEPControl_Writer writer;
    Interface_Static::SetCVal("write.step.schema", "AP242");
    if (writer.Transfer(compound, STEPControl_AsIs) != IFSelect_RetDone)
    {
        result.error = "STEP transfer failed";
        return result;
    }
    if (writer.Write(path.c_str()) != IFSelect_RetDone)
    {
        result.error = "STEP file write failed";
        return result;
    }

    std::error_code error;
    const auto status = std::filesystem::file_size(path, error);
    if (error)
    {
        result.error = "Could not verify exported file";
        return result;
    }

    result.success = true;
    result.fileSize = static_cast<std::uint64_t>(status);
    return result;
}

}
