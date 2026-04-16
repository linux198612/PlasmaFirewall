#include "protocol.h"

#include <QJsonArray>

namespace pf {


namespace pf {

QJsonObject FirewallPolicy::toJson() const {
    return QJsonObject{{"blockIncoming", blockIncoming}, {"blockOutgoing", blockOutgoing}};
}

FirewallPolicy FirewallPolicy::fromJson(const QJsonObject& obj) {
    FirewallPolicy policy;
    policy.blockIncoming = obj.value("blockIncoming").toBool(true);
    policy.blockOutgoing = obj.value("blockOutgoing").toBool(false);
    return policy;
}

QJsonObject DaemonMessage::toJson() const {
    return QJsonObject{{"type", type}, {"payload", payload}};
}

DaemonMessage DaemonMessage::fromJson(const QJsonObject& obj) {
    DaemonMessage msg;
    msg.type = obj.value("type").toString();
    msg.payload = obj.value("payload").toObject();
    return msg;
}


QJsonObject settingsToJson(const AppSettings& settings) {
    QJsonArray blocked;
    for (const auto& domain : settings.blockedDomains) {
        blocked.append(domain);
    }

    return QJsonObject{{"blockIncoming", settings.blockIncoming},
                       {"blockOutgoing", settings.blockOutgoing},
                       {"blockedDomains", blocked},
                       {"proxyPort", settings.proxyPort}};
}

AppSettings settingsFromJson(const QJsonObject& obj) {
    AppSettings settings;
    settings.blockIncoming = obj.value("blockIncoming").toBool(true);
    settings.blockOutgoing = obj.value("blockOutgoing").toBool(false);
    settings.proxyPort = obj.value("proxyPort").toInt(8080);

    const auto blocked = obj.value("blockedDomains").toArray();
    for (const auto& item : blocked) {
        const auto domain = item.toString().trimmed().toLower();
        if (!domain.isEmpty()) {
            settings.blockedDomains.append(domain);
        }
    }

    settings.blockedDomains.removeDuplicates();
    return settings;
}


} // namespace pf
