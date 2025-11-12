#include "LessonManifest.h"
#include <QJsonDocument>
#include <QJsonObject>

using namespace gt;

std::unique_ptr<LessonManifest> LessonManifest::fromJsonBytes(const QByteArray& data, QString* err) {
    QJsonParseError pe{};
    auto doc = QJsonDocument::fromJson(data, &pe);
    if (pe.error != QJsonParseError::NoError || !doc.isObject()) {
        if (err) *err = QStringLiteral("Invalid manifest JSON: %1").arg(pe.errorString());
        return nullptr;
    }
    auto obj = doc.object();
    auto man = std::unique_ptr<LessonManifest>(new LessonManifest());
    man->m_id = obj.value("id").toString();
    man->m_title = obj.value("title").toString();
    man->m_durationMs = obj.value("durationMs").toInt();
    auto ghost = obj.value("ghost").toObject();
    man->m_defaults.ghostOpacity = float(ghost.value("defaultOpacity").toDouble(0.55));
    man->m_defaults.stepMode = ghost.value("stepMode").toBool(true);
    man->m_defaults.snapStrength = float(ghost.value("snap").toDouble(0.2));
    man->m_defaults.diffOverlay = ghost.value("diffOverlay").toBool(false);
    return man;
}
