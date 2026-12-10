#ifndef DataExchange_h__
#define DataExchange_h__

#include <osg/ref_ptr>
#include <osg/Node>

#include <TopoDS_Shape.hxx>

#include <cstdint>
#include <vector>

struct DataExchangeOptions
{
    double meshDeflection = 0.1;
    bool buildEdges = true;
    bool smoothNormals = true;
    double edgeAngularDeflection = 0.1;
    double edgeCurvatureDeflection = 0.1;
};

osg::ref_ptr<osg::Node> convertTopoDSImageToOSG(const TopoDS_Shape& shape, const DataExchangeOptions& options = DataExchangeOptions());

struct PreviewMeshData
{
    std::vector<float> positions;
    std::vector<std::uint32_t> indices;
};

osg::ref_ptr<osg::Node> convertPreviewMeshToOSG(
    const PreviewMeshData& mesh,
    const DataExchangeOptions& options = DataExchangeOptions());

#endif
