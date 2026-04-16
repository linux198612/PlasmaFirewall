#pragma once

#include <QJsonObject>
#include <QString>
#include <QStringList>

namespace pf {

struct AppSettings {
    bool blockIncoming = true;
    bool blockOutgoing = false;
    QStringList blockedDomains;
    int proxyPort = 8080;
};

struct DaemonMessage {
    QString type;
    QJsonObject payload;

    QJsonObject toJson() const;
    static DaemonMessage fromJson(const QJsonObject& obj);
};

QJsonObject settingsToJson(const AppSettings& settings);
AppSettings settingsFromJson(const QJsonObject& obj);

} // namespace pf
