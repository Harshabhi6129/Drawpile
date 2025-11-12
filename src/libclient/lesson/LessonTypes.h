#pragma once
#include <QColor>
#include <QPointF>
#include <QVector>
#include <QString>
#include <QVariantMap>

namespace gt {

struct LessonDefaults {
    float ghostOpacity = 0.55f;
    bool  stepMode = true;
    float snapStrength = 0.2f;
    bool  diffOverlay = false;
};

struct BrushParams {
    QString presetName;
    float size = 5.0f;
    float opacity = 1.0f;
    QVariantMap engineParams;
};

using Polyline = QVector<QPointF>;

} // namespace gt
