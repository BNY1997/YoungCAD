// GeometryCorePlugin —— 将 KernelClient（TCP JSON 几何内核）包装为 fw::PluginInterface。
// 实现 youngcad::IGeometryService，注册 CadCommandDomain 到 CommandSetManager。

#include <YoungCADCore/IGeometryService.h>
#include <YoungCADCore/PreviewMeshData.h>
#include <YoungCADCore/CadCommandDomain.h>
#include <FwCore/PluginManager.h>
#include <FwCore/CommandSet.h>
#include <FwCore/ConsoleEngine.h>
#include "KernelClient.h"

#include <QJsonArray>
#include <QJsonObject>

using fw::PluginInterface;
using fw::PluginInfo;

class GeometryCorePluginImpl
    : public PluginInterface
    , public youngcad::IGeometryService
{
public:
    PluginInfo info() const override
    {
        return {"YoungCAD.GeometryCore", "1.0.0", "YoungCAD OCC 几何内核插件"};
    }

    bool initialize() override
    {
        youngcad::IGeometryService::setInstance(this);
        fw::CommandSetManager::instance().registerCommandObject(&m_cadDomain_);
        if (!m_client_.start())
        {
            fw::ConsoleEngine::instance().outputWarning(
                "几何内核启动失败，部分功能不可用");
        }
        return true;
    }

    void shutdown() override
    {
        fw::CommandSetManager::instance().unregisterCommandObject(&m_cadDomain_);
        youngcad::IGeometryService::setInstance(nullptr);
    }

    // ── IGeometryService ────────────────────────────────────────────────────

    bool createBox(const fw::String& name,
                   double x, double y, double z,
                   double w, double d, double h,
                   std::string& outId,
                   youngcad::PreviewMeshData& outMesh,
                   fw::String& outError) override
    {
        const QJsonObject resp = m_client_.createBox(
            QString::fromStdString(name.toStdString()),
            x, y, z, w, d, h);

        if (!resp.value("ok").toBool(false))
        {
            outError = fw::String(resp.value("error").toObject()
                                      .value("message").toString().toStdString());
            return false;
        }

        outId = resp.value("result").toObject()
                    .value("object_id").toString().toStdString();

        return fetchPreview(outId, outMesh, outError);
    }

    bool booleanCut(const std::string& targetId,
                    const std::string& toolId,
                    std::string& outId,
                    youngcad::PreviewMeshData& outMesh,
                    fw::String& outError) override
    {
        const QJsonObject resp = m_client_.booleanCut(
            QString::fromStdString(targetId),
            QString::fromStdString(toolId));

        if (!resp.value("ok").toBool(false))
        {
            outError = fw::String(resp.value("error").toObject()
                                      .value("message").toString().toStdString());
            return false;
        }

        outId = resp.value("result").toObject()
                    .value("object_id").toString().toStdString();

        return fetchPreview(outId, outMesh, outError);
    }

    bool getPreview(const std::string& objectId,
                    double deflection,
                    youngcad::PreviewMeshData& outMesh) override
    {
        fw::String dummy;
        return fetchPreview(objectId, outMesh, dummy, deflection);
    }

private:
    bool fetchPreview(const std::string& objectId,
                      youngcad::PreviewMeshData& outMesh,
                      fw::String& outError,
                      double deflection = 0.1)
    {
        const QJsonObject resp = m_client_.getPreview(
            QString::fromStdString(objectId), deflection);

        if (!resp.value("ok").toBool(false))
        {
            outError = fw::String(resp.value("error").toObject()
                                      .value("message").toString().toStdString());
            return false;
        }

        const QJsonObject result   = resp.value("result").toObject();
        const QJsonArray  positions = result.value("positions").toArray();
        const QJsonArray  indices   = result.value("indices").toArray();

        outMesh.positions.clear();
        outMesh.positions.reserve(static_cast<size_t>(positions.size()));
        for (const QJsonValue& v : positions)
            outMesh.positions.push_back(static_cast<float>(v.toDouble()));

        outMesh.indices.clear();
        outMesh.indices.reserve(static_cast<size_t>(indices.size()));
        for (const QJsonValue& v : indices)
            outMesh.indices.push_back(static_cast<uint32_t>(v.toInt()));

        return true;
    }

    KernelClient                m_client_;
    youngcad::CadCommandDomain  m_cadDomain_;
};

extern "C" FW_PLUGIN_EXPORT fw::PluginInterface* createPlugin()        { return new GeometryCorePluginImpl(); }
extern "C" FW_PLUGIN_EXPORT void destroyPlugin(fw::PluginInterface* p) { delete p; }
