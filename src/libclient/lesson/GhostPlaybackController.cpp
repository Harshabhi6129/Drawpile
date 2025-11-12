#include "GhostPlaybackController.h"
#include "UserDrawingDetector.h"
#include "libclient/canvas/paintengine.h"
#include "libclient/drawdance/canvasstate.h"
#include "LessonLoader.h"
#include "LessonManifest.h"
extern "C" {
#include <dpimpex/load.h>
#include <dpcommon/common.h>
}
#include <QtMath>
#include <QDebug>
#include <QSettings>
#include <QFileInfo>

using namespace gt;

GhostPlaybackController::GhostPlaybackController(QObject* p) : QObject(p) {
    m_drawingDetector = new UserDrawingDetector(this);
    connect(m_drawingDetector, &UserDrawingDetector::drawingFinished,
            this, [this]() {
                if (m_interactiveMode && m_waitingForUser) {
                    // Auto-complete stroke when user stops drawing
                    userStrokeCompleted();
                }
            });
}

bool GhostPlaybackController::openLessonDir(const QString& dir, QString* err) {
    if (!m_paintEngine) {
        if (err) *err = "No paint engine set";
        return false;
    }
    
    // Load the lesson manifest
    LessonLoader loader(dir);
    if (!loader.open(err)) {
        return false;
    }
    
    auto manifest = loader.manifest(err);
    if (!manifest) {
        return false;
    }
    
    m_recordingPath = dir + "/recording.dprec";
    qDebug() << "Attempting to load recording:" << m_recordingPath;
    
    // Always use demo mode for now to avoid crashes
    // TODO: Implement safe recording loading later
    qDebug() << "Using safe demo mode to prevent crashes";
    
    m_hasIndex = false;
    m_totalStrokes = 5; // Default stroke count for demo
    qDebug() << "Demo mode: using" << m_totalStrokes << "default strokes";
    
    // Set duration from manifest
    setDurationMs(manifest->durationMs());
    
    // Initialize stroke tracking
    m_currentStroke = m_totalStrokes > 0 ? 0 : -1;
    
    if (m_currentStroke >= 0) {
        updateCurrentStroke();
        emit strokeChanged(m_currentStroke);
    }
    
    return true;
}

void GhostPlaybackController::setPaintEngine(canvas::PaintEngine* engine) {
    m_paintEngine = engine;
    if (m_drawingDetector) {
        m_drawingDetector->setPaintEngine(engine);
    }
}

void GhostPlaybackController::setDurationMs(qint64 ms) {
    m_duration = qMax<qint64>(0, ms);
    if (m_position > m_duration) {
        m_position = m_duration;
        emit positionChanged(m_position);
    }
}

void GhostPlaybackController::setPositionMs(qint64 ms) {
    const qint64 clamped = qBound<qint64>(0, ms, m_duration);
    if (clamped == m_position) return;
    m_position = clamped;
    emit positionChanged(m_position);
    updateCurrentStroke();
}

void GhostPlaybackController::setOpacity(int percent) {
    const int clamped = qBound(0, percent, 100);
    if (clamped == m_opacity) return;
    m_opacity = clamped;
    emit opacityChanged(m_opacity);
}

void GhostPlaybackController::play() {
    if (!m_playing) {
        m_playing = true;
        emit playingChanged(true);
    }
}

void GhostPlaybackController::pause() {
    if (m_playing) {
        m_playing = false;
        emit playingChanged(false);
    }
}

bool GhostPlaybackController::nextStroke() {
    if (!m_paintEngine || !m_hasIndex) return false;
    
    if (m_currentStroke < m_totalStrokes - 1) {
        // Step to next stroke in recording
        auto result = m_paintEngine->skipPlaybackBy(1, false);
        if (result == DP_PLAYER_SUCCESS || result == DP_PLAYER_RECORDING_END) {
            m_currentStroke++;
            updateCurrentStroke();
            emit strokeChanged(m_currentStroke);
            
            // In interactive mode, automatically wait for user
            if (m_interactiveMode) {
                m_waitingForUser = true;
                emit waitingForUserChanged(true);
                emit strokeReadyForTracing(m_currentStroke);
            }
            
            return true;
        } else {
            qDebug() << "Failed to skip to next stroke:" << DP_error();
        }
    }
    return false;
}

bool GhostPlaybackController::previousStroke() {
    if (!m_paintEngine || !m_hasIndex) return false;
    
    if (m_currentStroke > 0) {
        // Step back to previous stroke
        auto result = m_paintEngine->skipPlaybackBy(-1, false);
        if (result == DP_PLAYER_SUCCESS) {
            m_currentStroke--;
            updateCurrentStroke();
            emit strokeChanged(m_currentStroke);
            return true;
        } else {
            qDebug() << "Failed to skip to previous stroke:" << DP_error();
        }
    }
    return false;
}

StrokeInfo GhostPlaybackController::getCurrentStroke() const {
    StrokeInfo info;
    info.strokeIndex = m_currentStroke;
    
    // For now, return placeholder data
    // TODO: Extract actual stroke data from paint engine
    info.toolName = "Brush";
    info.color = QColor(100, 100, 255, 128); // Semi-transparent blue
    info.brushSize = 5.0f;
    
    // Generate a simple test stroke
    if (m_currentStroke >= 0) {
        for (int i = 0; i < 10; i++) {
            info.points.append(QPointF(100 + i * 10, 100 + qSin(i * 0.5) * 20));
        }
    }
    
    return info;
}

void GhostPlaybackController::updateCurrentStroke() {
    renderCurrentStroke();
}

void GhostPlaybackController::renderCurrentStroke() {
    if (!m_paintEngine || m_currentStroke < 0) {
        emit frameReady(QImage());
        return;
    }
    
    // Check cache first
    if (m_frameCache.contains(m_currentStroke)) {
        emit frameReady(m_frameCache[m_currentStroke]);
        return;
    }
    
    // Get clean frame from paint engine
    QImage ghostFrame = m_paintEngine->renderPixmap();
    
    QImage finalFrame;
    if (!ghostFrame.isNull()) {
        finalFrame = createIsolatedGhostFrame(ghostFrame);
    } else {
        finalFrame = createPlaceholderFrame();
    }
    
    // Cache the frame (with size limit)
    if (m_frameCache.size() >= m_maxCacheSize) {
        // Remove oldest entry
        auto it = m_frameCache.begin();
        m_frameCache.erase(it);
    }
    m_frameCache[m_currentStroke] = finalFrame;
    
    emit frameReady(finalFrame);
}

QImage GhostPlaybackController::createIsolatedGhostFrame(const QImage& sourceFrame) {
    QImage ghostFrame(sourceFrame.size(), QImage::Format_ARGB32);
    ghostFrame.fill(Qt::transparent);
    
    QPainter painter(&ghostFrame);
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    painter.setOpacity(m_opacity / 100.0);
    
    // Apply ghost effect with blue tint
    painter.setOpacity(m_opacity / 100.0 * 0.7);
    QImage tintedFrame = sourceFrame;
    QPainter tintPainter(&tintedFrame);
    tintPainter.setCompositionMode(QPainter::CompositionMode_Overlay);
    tintPainter.fillRect(tintedFrame.rect(), QColor(100, 150, 255, 80));
    tintPainter.end();
    
    painter.drawImage(0, 0, tintedFrame);
    painter.end();
    
    return ghostFrame;
}

QImage GhostPlaybackController::createPlaceholderFrame() {
    QImage placeholder(600, 400, QImage::Format_ARGB32);
    placeholder.fill(Qt::transparent);
    
    QPainter painter(&placeholder);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw stroke indicator
    painter.setPen(QPen(QColor(100, 150, 255, 150), 3));
    painter.setBrush(QBrush(QColor(100, 150, 255, 50)));
    
    QRect textRect(50, 180, 500, 40);
    painter.drawRoundedRect(textRect, 10, 10);
    
    painter.setPen(QColor(100, 150, 255, 200));
    QFont font = painter.font();
    font.setPointSize(14);
    painter.setFont(font);
    
    QString text = QString("Stroke %1 of %2 - Ready to trace")
                   .arg(m_currentStroke + 1).arg(m_totalStrokes);
    painter.drawText(textRect, Qt::AlignCenter, text);
    
    return placeholder;
}

void GhostPlaybackController::saveProgress() const {
    if (m_recordingPath.isEmpty()) return;
    
    QSettings settings;
    QString key = getProgressKey();
    settings.setValue(key + "/currentStroke", m_currentStroke);
    settings.setValue(key + "/interactiveMode", m_interactiveMode);
    settings.setValue(key + "/opacity", m_opacity);
}

bool GhostPlaybackController::loadProgress() {
    if (m_recordingPath.isEmpty()) return false;
    
    QSettings settings;
    QString key = getProgressKey();
    
    if (!settings.contains(key + "/currentStroke")) {
        return false;
    }
    
    int savedStroke = settings.value(key + "/currentStroke", -1).toInt();
    bool savedInteractive = settings.value(key + "/interactiveMode", false).toBool();
    int savedOpacity = settings.value(key + "/opacity", 50).toInt();
    
    if (savedStroke >= 0 && savedStroke < m_totalStrokes) {
        // Jump to saved position
        if (m_paintEngine->jumpPlaybackTo(savedStroke) == DP_PLAYER_SUCCESS) {
            m_currentStroke = savedStroke;
            setOpacity(savedOpacity);
            setInteractiveMode(savedInteractive);
            updateCurrentStroke();
            emit strokeChanged(m_currentStroke);
            return true;
        }
    }
    
    return false;
}

QString GhostPlaybackController::getProgressKey() const {
    // Use recording file path as unique key
    return "GhostTraceProgress/" + QFileInfo(m_recordingPath).baseName();
}

bool GhostPlaybackController::startFirstStroke() {
    if (!m_paintEngine || !m_hasIndex || m_totalStrokes == 0) {
        return false;
    }
    
    // Jump to beginning and step to first stroke
    auto result = m_paintEngine->jumpPlaybackTo(0);
    if (result == DP_PLAYER_SUCCESS) {
        m_currentStroke = 0;
        updateCurrentStroke();
        emit strokeChanged(m_currentStroke);
        return true;
    }
    
    qDebug() << "Failed to start first stroke:" << DP_error();
    return false;
}

void GhostPlaybackController::setInteractiveMode(bool interactive) {
    if (m_interactiveMode != interactive) {
        m_interactiveMode = interactive;
        m_waitingForUser = false;
        
        if (interactive) {
            if (m_drawingDetector) {
                m_drawingDetector->startMonitoring();
            }
            if (m_currentStroke >= 0) {
                // Show current stroke and wait for user
                m_waitingForUser = true;
                emit waitingForUserChanged(true);
                emit strokeReadyForTracing(m_currentStroke);
            }
        } else {
            if (m_drawingDetector) {
                m_drawingDetector->stopMonitoring();
            }
        }
    }
}

void GhostPlaybackController::userStrokeCompleted() {
    if (!m_interactiveMode || !m_waitingForUser) return;
    
    m_waitingForUser = false;
    emit waitingForUserChanged(false);
    
    // Save progress
    saveProgress();
    emit progressSaved();
    
    // Check if lesson is complete
    if (m_currentStroke >= m_totalStrokes - 1) {
        emit lessonCompleted();
        return;
    }
    
    // Auto-advance to next stroke
    if (nextStroke()) {
        // Show next stroke and wait again
        m_waitingForUser = true;
        emit waitingForUserChanged(true);
        emit strokeReadyForTracing(m_currentStroke);
    }
}

void GhostPlaybackController::tick(int deltaMs) {
    if (!m_playing || m_duration <= 0) return;
    
    // In interactive mode, don't auto-advance time
    if (m_interactiveMode && m_waitingForUser) return;
    
    setPositionMs(m_position + deltaMs);
    if (m_position >= m_duration) {
        m_position = m_duration;
        emit positionChanged(m_position);
        pause();
    }
}