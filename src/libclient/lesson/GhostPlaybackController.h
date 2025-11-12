#pragma once
extern "C" {
#include <dpengine/player.h>
}
#include <QObject>
#include <QImage>
#include <QString>
#include <QVector>
#include <QPointF>
#include <QColor>
#include <QHash>

namespace canvas {
class PaintEngine;
}

namespace gt {
class UserDrawingDetector;

struct StrokeInfo {
    int strokeIndex = -1;
    QString toolName;
    QColor color;
    float brushSize = 1.0f;
    QVector<QPointF> points;
};

class GhostPlaybackController final : public QObject {
    Q_OBJECT
public:
    explicit GhostPlaybackController(QObject* parent=nullptr);

    bool openLessonDir(const QString& dir, QString* err);
    void setPaintEngine(canvas::PaintEngine* engine);
    
    void setDurationMs(qint64 ms);
    qint64 durationMs() const { return m_duration; }

    void setPositionMs(qint64 ms);
    qint64 positionMs() const { return m_position; }

    void setOpacity(int percent);
    int opacity() const { return m_opacity; }

    void play();
    void pause();
    bool isPlaying() const { return m_playing; }

    // Step-by-step navigation
    bool nextStroke();
    bool previousStroke();
    int currentStrokeIndex() const { return m_currentStroke; }
    int totalStrokes() const { return m_totalStrokes; }

    // Interactive tracing mode
    void setInteractiveMode(bool interactive);
    bool isInteractiveMode() const { return m_interactiveMode; }
    void userStrokeCompleted();
    bool isWaitingForUser() const { return m_waitingForUser; }

    // Get current stroke info for ghost rendering
    StrokeInfo getCurrentStroke() const;
    
    // Start at first stroke
    bool startFirstStroke();
    
    // Progress persistence
    void saveProgress() const;
    bool loadProgress();
    QString getProgressKey() const;

    void tick(int deltaMs);

signals:
    void positionChanged(qint64 ms);
    void playingChanged(bool playing);
    void opacityChanged(int percent);
    void frameReady(const QImage& frame);
    void strokeChanged(int strokeIndex);
    void waitingForUserChanged(bool waiting);
    void strokeReadyForTracing(int strokeIndex);
    void lessonCompleted();
    void progressSaved();

private:
    void updateCurrentStroke();
    void renderCurrentStroke();
    QImage createIsolatedGhostFrame(const QImage& sourceFrame);
    QImage createPlaceholderFrame();
    
    canvas::PaintEngine* m_paintEngine = nullptr;
    UserDrawingDetector* m_drawingDetector = nullptr;
    QString m_recordingPath;
    
    qint64 m_duration = 0;
    qint64 m_position = 0;
    int m_opacity = 50;
    bool m_playing = false;
    
    int m_currentStroke = -1;
    int m_totalStrokes = 0;
    bool m_hasIndex = false;
    
    // Interactive tracing state
    bool m_interactiveMode = false;
    bool m_waitingForUser = false;
    
    // Performance optimization
    QHash<int, QImage> m_frameCache;
    int m_maxCacheSize = 10;
};

} // namespace gt