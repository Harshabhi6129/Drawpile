#pragma once
#include <memory>
#include <QString>
#include "LessonTypes.h"

class QIODevice;

namespace gt {

class LessonManifest {
public:
    static std::unique_ptr<LessonManifest> fromJsonBytes(const QByteArray& data, QString* err);

    const QString& id() const { return m_id; }
    const QString& title() const { return m_title; }
    int durationMs() const { return m_durationMs; }
    const LessonDefaults& defaults() const { return m_defaults; }

private:
    QString m_id, m_title;
    int m_durationMs = 0;
    LessonDefaults m_defaults;
};

} // namespace gt
