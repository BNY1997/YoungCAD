#pragma once

#include <QObject>
#include <QProcess>
#include <QJsonObject>
#include <QTcpSocket>
#include <QFileInfo>

class KernelClient : public QObject
{
    Q_OBJECT

public:
    explicit KernelClient(QObject* parent = nullptr);
    ~KernelClient() override;

    bool start();
    bool healthy();
    QJsonObject createBox(const QString& name,
                          double x, double y, double z,
                          double width, double depth, double height);
    QJsonObject booleanCut(const QString& targetId, const QString& toolId);
    QJsonObject listObjects();
    QJsonObject getPreview(const QString& objectId = QString(),
                           double deflection = 0.1);
    QJsonObject exportModel(const QString& format,
                            const QString& preset,
                            const QString& path,
                            const QStringList& objectIds);

private:
    QJsonObject call(const QString& method, const QJsonObject& params);
    QString executablePath() const;

    QProcess m_process;
    QTcpSocket m_socket;
    std::uint64_t m_nextRequestId = 1;
};
