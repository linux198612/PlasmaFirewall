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


namespace pf {

struct FirewallPolicy {
    bool blockIncoming = true;
    bool blockOutgoing = false;

    QJsonObject toJson() const;
    static FirewallPolicy fromJson(const QJsonObject& obj);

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
