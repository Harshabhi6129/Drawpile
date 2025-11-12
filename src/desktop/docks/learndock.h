#pragma once

#include "desktop/docks/dockbase.h"

#include <QWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QCheckBox>

namespace docks {

class LearnDock final : public DockBase {
    Q_OBJECT
public:
    explicit LearnDock(QWidget* parent = nullptr);

    // API called by MainWindow / controller
    void setDurationMs(qint64 ms);
    void setPositionMs(qint64 ms);
    void setOpacity(int percent);      // 0..100
    void setStatusText(const QString& text);
    void setStrokeProgress(int current, int total);
    void setWaitingForUser(bool waiting);

signals:
    // Emitted to the controller
    void playRequested();
    void pauseRequested();
    void seekRequested(qint64 posMs);
    void opacityChanged(int percent);
    void nextStrokeRequested();
    void previousStrokeRequested();
    void interactiveModeChanged(bool interactive);
    void userStrokeCompleted();

private slots:
    void onPlay();
    void onPause();
    void onSeek(int sliderValue);
    void onOpacity(int percent);
    void onNextStroke();
    void onPreviousStroke();
    void onInteractiveModeToggled(bool checked);
    void onStrokeCompleted();

private:
    // UI
    QWidget*   m_container = nullptr;
    QPushButton* m_playBtn = nullptr;
    QPushButton* m_pauseBtn = nullptr;
    QPushButton* m_prevStrokeBtn = nullptr;
    QPushButton* m_nextStrokeBtn = nullptr;
    QSlider*     m_pos = nullptr;        // 0..duration
    QLabel*      m_posLabel = nullptr;   // "1234 / 60000 ms"
    QSlider*     m_opacity = nullptr;    // 0..100
    QLabel*      m_status = nullptr;
    QLabel*      m_strokeProgress = nullptr; // "Stroke 5 / 120"
    QCheckBox*   m_interactiveMode = nullptr;
    QPushButton* m_strokeDoneBtn = nullptr;

    // State
    qint64 m_durationMs = 0;
};

} // namespace docks