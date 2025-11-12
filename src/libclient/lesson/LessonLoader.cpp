#include "LessonLoader.h"
#include "LessonManifest.h"
#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QBuffer>

using namespace gt;

LessonLoader::LessonLoader(const QString& path) : m_path(path) {}

bool LessonLoader::open(QString* err) {
    // MVP: accept either:
    //  - a directory containing recording.dprec + manifest.json
    //  - or a single .dprec alongside a manifest.json
    QFileInfo fi(m_path);
    QDir dir = fi.isDir() ? QDir(m_path) : fi.dir();

    QString manifestPath = dir.absoluteFilePath("manifest.json");
    QFile mf(manifestPath);
    if (!mf.open(QIODevice::ReadOnly)) {
        if (err) *err = QStringLiteral("manifest.json not found at %1").arg(manifestPath);
        return false;
    }
    m_manifestRaw = mf.readAll();

    if (fi.isFile() && fi.suffix() == "dprec") {
        m_dprecPath = fi.absoluteFilePath();
    } else {
        QString dprec = dir.absoluteFilePath("recording.dprec");
        if (!QFileInfo::exists(dprec)) {
            if (err) *err = QStringLiteral("recording.dprec not found in %1").arg(dir.absolutePath());
            return false;
        }
        m_dprecPath = dprec;
    }
    return true;
}

std::unique_ptr<LessonManifest> LessonLoader::manifest(QString* err) const {
    return LessonManifest::fromJsonBytes(m_manifestRaw, err);
}

std::unique_ptr<QIODevice> LessonLoader::openRecordingStream(QString* err) const {
    QFile* f = new QFile(m_dprecPath);
    if (!f->open(QIODevice::ReadOnly)) {
        if (err) *err = QStringLiteral("Failed to open %1").arg(m_dprecPath);
        delete f;
        return nullptr;
    }
    return std::unique_ptr<QIODevice>(f);
}
