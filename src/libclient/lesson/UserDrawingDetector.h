#pragma once
#include <QObject>
#include <QTimer>

namespace canvas {
class PaintEngine;
}

namespace gt {

class UserDrawingDetector final : public QObject {
    Q_OBJECT
public:
    explicit UserDrawingDetector(QObject* parent = nullptr);
    
    void setPaintEngine(canvas::PaintEngine* engine);
    void startMonitoring();
    void stopMonitoring();
    
    bool isDrawing() const { return m_isDrawing; }

signals:
    void drawingStarted();
    void drawingFinished();

private slots:
    void checkDrawingActivity();

private:
    canvas::PaintEngine* m_paintEngine = nullptr;
    QTimer* m_monitorTimer = nullptr;
    bool m_isDrawing = false;
    bool m_wasDrawing = false;
    int m_lastMessageCount = 0;
};

} // namespace gt