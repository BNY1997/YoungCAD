#pragma once

#include <YoungCADCore/Export.h>
#include <YoungCADCore/PreviewMeshData.h>
#include <FwCore/String.h>
#include <string>

namespace youngcad {

// 几何服务抽象接口。
// GeometryCorePlugin 实现此接口并通过 setInstance() 注册单例。
// CadCommandDomain 通过 instance() 调用几何操作。
class YOUNGCADCORE_EXPORT IGeometryService
{
public:
    virtual ~IGeometryService() = default;

    virtual bool createBox(const fw::String& name,
                           double x, double y, double z,
                           double w, double d, double h,
                           std::string&    outId,
                           PreviewMeshData& outMesh,
                           fw::String&     outError) = 0;

    virtual bool booleanCut(const std::string& targetId,
                            const std::string& toolId,
                            std::string&       outId,
                            PreviewMeshData&   outMesh,
                            fw::String&        outError) = 0;

    virtual bool getPreview(const std::string& objectId,
                            double             deflection,
                            PreviewMeshData&   outMesh) = 0;

    static IGeometryService* instance() noexcept;
    static void              setInstance(IGeometryService* svc) noexcept;

private:
    static IGeometryService* s_instance_;
};

} // namespace youngcad
