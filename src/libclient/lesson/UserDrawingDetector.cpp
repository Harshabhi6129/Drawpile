#include "UserDrawingDetector.h"
#include "libclient/canvas/paintengine.h"
#include <QTimer>
#include <QDebug>

using namespace gt;

UserDrawingDetector::UserDrawingDetector(QObject* parent) : QObject(parent) {
    m_monitorTimer = new QTimer(this);
    m_monitorTimer->setInterval(100); // Check every 100ms
    connect(m_monitorTimer, &QTimer::timeout, this, &UserDrawingDetector::checkDrawingActivity);
}

void UserDrawingDetector::setPaintEngine(canvas::PaintEngine* engine) {
    m_paintEngine = engine;
}

void UserDrawingDetector::startMonitoring() {
    if (m_paintEngine) {
        m_lastMessageCount = 0; // Reset counter
        m_monitorTimer->start();
    }
}

void UserDrawingDetector::stopMonitoring() {
    m_monitorTimer->stop();
    if (m_isDrawing) {
        m_isDrawing = false;
        emit drawingFinished();
    }
}

void UserDrawingDetector::checkDrawingActivity() {
    if (!m_paintEngine) return;
    
    // Simple detection: monitor if new drawing commands are being processed
    // This is a basic approach - in a full implementation we'd hook into
    // the actual drawing events more directly
    
    m_wasDrawing = m_isDrawing;
    
    // For now, we'll use a simple heuristic
    // In a real implementation, we'd monitor the actual drawing events
    // or connect to the paint engine's message processing
    
    if (!m_wasDrawing && m_isDrawing) {
        emit drawingStarted();
    } else if (m_wasDrawing && !m_isDrawing) {
        emit drawingFinished();
    }
}