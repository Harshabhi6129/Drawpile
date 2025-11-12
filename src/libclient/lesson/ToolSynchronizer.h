#pragma once
#include <QObject>
#include <QColor>
#include <QString>
#include <QVariantMap>

namespace canvas {
class PaintEngine;
}

namespace tools {
class ToolController;
}

namespace gt {

struct ToolState {
    QString toolName;
    QColor color;
    float brushSize = 5.0f;
    int layerId = 0;
    QVariantMap properties;
};

class ToolSynchronizer final : public QObject {
    Q_OBJECT
public:
    explicit ToolSynchronizer(QObject* parent = nullptr);
    
    void setPaintEngine(canvas::PaintEngine* engine);
    void setToolController(tools::ToolController* controller);
    
    // Extract tool state from current recording position
    ToolState getCurrentToolState() const;
    
    // Apply tool state to user's tools
    void applyToolState(const ToolState& state);
    
    bool isEnabled() const { return m_enabled; }
    void setEnabled(bool enabled) { m_enabled = enabled; }

signals:
    void toolChanged(const QString& toolName);
    void colorChanged(const QColor& color);
    void brushSizeChanged(float size);

private:
    canvas::PaintEngine* m_paintEngine = nullptr;
    tools::ToolController* m_toolController = nullptr;
    bool m_enabled = true;
    ToolState m_lastState;
};

} // namespace gt