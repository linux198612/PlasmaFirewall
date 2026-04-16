#include "protocol.h"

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

} // namespace pf
