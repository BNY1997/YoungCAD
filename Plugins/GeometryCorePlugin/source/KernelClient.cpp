#include "KernelClient.h"

#include <QCoreApplication>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QProcessEnvironment>
#include <QTextStream>
#include <QHostAddress>

KernelClient::KernelClient(QObject* parent)
    : QObject(parent)
{
}

KernelClient::~KernelClient()
{
    if (m_process.state() != QProcess::NotRunning)
    {
        m_process.closeWriteChannel();
        m_process.waitForFinished(2000);
        if (m_process.state() != QProcess::NotRunning)
            m_process.kill();
    }
}

QString KernelClient::executablePath() const
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString local = QDir(appDir).filePath(QStringLiteral("YoungCADKernel.exe"));
    if (QFileInfo::exists(local))
        return local;
    return QDir::cleanPath(QCoreApplication::applicationDirPath() +
                           QStringLiteral("/../../../build/bin/Release/YoungCADKernel.exe"));
}

bool KernelClient::start()
{
    if (m_socket.state() == QAbstractSocket::ConnectedState)
        return true;

    m_socket.connectToHost(QHostAddress::LocalHost, 27182);
    if (m_socket.waitForConnected(500))
        return true;

    if (m_process.state() == QProcess::Running)
        return false;

    QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
    const QString repositoryRoot = QDir::cleanPath(
        QCoreApplication::applicationDirPath() +
        QStringLiteral("/../../.."));
    const QString occRoot = QDir(repositoryRoot).filePath(QStringLiteral("packages/OCC"));
    const QString occBind = QDir(occRoot).filePath(QStringLiteral("win64/vc14/bind"));
    const QString occResources = QDir(occRoot).filePath(QStringLiteral("src"));

    environment.insert(QStringLiteral("PATH"),
                       occBind + QStringLiteral(";") + environment.value(QStringLiteral("PATH")));
    environment.insert(QStringLiteral("CASROOT"), occRoot);
    environment.insert(QStringLiteral("CSF_LANGUAGE"), QStringLiteral("us"));
    environment.insert(QStringLiteral("CSF_STEPDefaults"),
                       QDir(occResources).filePath(QStringLiteral("XSTEPResource")));
    environment.insert(QStringLiteral("CSF_SHMessage"),
                       QDir(occResources).filePath(QStringLiteral("SHMessage")));
    environment.insert(QStringLiteral("CSF_MDTVTexturesDirectory"),
                       QDir(occResources).filePath(QStringLiteral("Textures")));
    m_process.setProcessEnvironment(environment);
    m_process.setProgram(executablePath());
    m_process.setArguments({QStringLiteral("--tcp")});
    m_process.start();
    if (!m_process.waitForStarted(5000))
        return false;

    m_socket.connectToHost(QHostAddress::LocalHost, 27182);
    return m_socket.waitForConnected(5000);
}

bool KernelClient::healthy()
{
    if (!start())
        return false;
    const QJsonObject response = call(QStringLiteral("health"), {});
    return response.value(QStringLiteral("ok")).toBool(false);
}

QJsonObject KernelClient::call(const QString& method, const QJsonObject& params)
{
    if (!start())
        return {
            { "ok", false },
            { "error", QJsonObject{
                { "code", "KERNEL_NOT_STARTED" },
                { "message", "YoungCADKernel.exe could not be started" }
            } }
        };

    QJsonObject request = params;
    request.insert(QStringLiteral("request_id"),
                   QString::number(m_nextRequestId++));
    request.insert(QStringLiteral("method"), method);

    const QByteArray payload =
        QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n';
    m_socket.write(payload);
    m_socket.flush();
    if (!m_socket.waitForReadyRead(10000))
        return {
            { "ok", false },
            { "error", QJsonObject{
                { "code", "KERNEL_TIMEOUT" },
                { "message", "The geometry kernel did not respond" }
            } }
        };

    const QByteArray line = m_socket.readLine();
    m_socket.disconnectFromHost();
    if (m_socket.state() != QAbstractSocket::UnconnectedState)
        m_socket.waitForDisconnected(1000);
    QJsonParseError parseError;
    const QJsonDocument document =
        QJsonDocument::fromJson(line, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject())
        return {
            { "ok", false },
            { "error", QJsonObject{
                { "code", "INVALID_RESPONSE" },
                { "message", "The geometry kernel returned invalid JSON" }
            } }
        };
    return document.object();
}

QJsonObject KernelClient::createBox(const QString& name,
                                    double x, double y, double z,
                                    double width, double depth, double height)
{
    return call(QStringLiteral("create_box"), {
        { "name", name },
        { "x", x }, { "y", y }, { "z", z },
        { "width", width }, { "depth", depth }, { "height", height }
    });
}

QJsonObject KernelClient::booleanCut(const QString& targetId,
                                     const QString& toolId)
{
    return call(QStringLiteral("boolean_cut"), {
        { "target_id", targetId },
        { "tool_id", toolId }
    });
}

QJsonObject KernelClient::listObjects()
{
    return call(QStringLiteral("list_objects"), {});
}

QJsonObject KernelClient::getPreview(const QString& objectId,
                                     double deflection)
{
    return call(QStringLiteral("get_preview"), {
        { "object_id", objectId },
        { "deflection", deflection }
    });
}

QJsonObject KernelClient::exportModel(const QString& format,
                                      const QString& preset,
                                      const QString& path,
                                      const QStringList& objectIds)
{
    QJsonArray ids;
    for (const QString& id : objectIds)
        ids.append(id);
    return call(QStringLiteral("export_model"), {
        { "format", format },
        { "preset", preset },
        { "path", path },
        { "objects", ids }
    });
}
