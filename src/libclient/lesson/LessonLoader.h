#pragma once
#include <memory>
#include <QString>
#include <QByteArray>

class QIODevice;

namespace gt {
class LessonManifest;

class LessonLoader {
public:
    explicit LessonLoader(const QString& path);
    bool open(QString* err);

    std::unique_ptr<LessonManifest> manifest(QString* err) const;
    // For MVP skeleton we load raw .dprec next to a .json manifest (zip support later)
    std::unique_ptr<QIODevice> openRecordingStream(QString* err) const;

private:
    QString m_path;          // path to .dplesson (future) or folder/file
    QByteArray m_manifestRaw;
    QString m_dprecPath;
};

} // namespace gt
