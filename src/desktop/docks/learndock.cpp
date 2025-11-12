#include "desktop/docks/learndock.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QIcon>

namespace docks {

static inline QString msText(qint64 v) {
    return QString::number(v) + " ms";
}

LearnDock::LearnDock(QWidget* parent)
    : DockBase(
          /*full*/  tr("Learn"),
          /*short*/ tr("Learn"),
          /*icon*/  QIcon(),    // add an icon later if you want
          parent)
{
    // Container inside the dock (important!)
    m_container = new QWidget(this);
    auto* v = new QVBoxLayout(m_container);
    v->setContentsMargins(8, 8, 8, 8);
    v->setSpacing(6);

    // Row 1: transport
    {
        auto* row = new QHBoxLayout();
        m_playBtn  = new QPushButton(tr("▶"), m_container);
        m_pauseBtn = new QPushButton(tr("⏸"), m_container);
        m_prevStrokeBtn = new QPushButton(tr("◀◀"), m_container);
        m_nextStrokeBtn = new QPushButton(tr("▶▶"), m_container);
        m_pos      = new QSlider(Qt::Horizontal, m_container);
        m_posLabel = new QLabel(msText(0), m_container);

        m_playBtn->setFixedWidth(36);
        m_pauseBtn->setFixedWidth(36);
        m_prevStrokeBtn->setFixedWidth(36);
        m_nextStrokeBtn->setFixedWidth(36);
        m_pos->setRange(0, 0);  // setDurationMs will widen this

        m_prevStrokeBtn->setToolTip(tr("Previous Stroke"));
        m_nextStrokeBtn->setToolTip(tr("Next Stroke"));

        row->addWidget(m_prevStrokeBtn);
        row->addWidget(m_playBtn);
        row->addWidget(m_pauseBtn);
        row->addWidget(m_nextStrokeBtn);
        row->addWidget(m_pos, 1);
        row->addWidget(m_posLabel);
        v->addLayout(row);

        connect(m_playBtn,  &QPushButton::clicked, this, &LearnDock::onPlay);
        connect(m_pauseBtn, &QPushButton::clicked, this, &LearnDock::onPause);
        connect(m_prevStrokeBtn, &QPushButton::clicked, this, &LearnDock::onPreviousStroke);
        connect(m_nextStrokeBtn, &QPushButton::clicked, this, &LearnDock::onNextStroke);
        connect(m_pos, &QSlider::valueChanged, this, &LearnDock::onSeek);
    }

    // Row 2: opacity
    {
        auto* row = new QHBoxLayout();
        auto* lab = new QLabel(tr("Opacity"), m_container);
        m_opacity = new QSlider(Qt::Horizontal, m_container);
        m_opacity->setRange(0, 100);
        m_opacity->setValue(60);

        row->addWidget(lab);
        row->addWidget(m_opacity, 1);
        v->addLayout(row);

        connect(m_opacity, &QSlider::valueChanged, this, &LearnDock::onOpacity);
    }

    // Row 3: Interactive mode
    {
        auto* row = new QHBoxLayout();
        m_interactiveMode = new QCheckBox(tr("Interactive Tracing"), m_container);
        m_strokeDoneBtn = new QPushButton(tr("Stroke Done"), m_container);
        
        m_strokeDoneBtn->setEnabled(false);
        m_strokeDoneBtn->setStyleSheet("QPushButton:enabled { background-color: #4CAF50; color: white; }");
        m_strokeDoneBtn->setShortcut(QKeySequence(Qt::Key_Space));
        m_strokeDoneBtn->setToolTip(tr("Complete current stroke (Space)"));
        
        row->addWidget(m_interactiveMode);
        row->addWidget(m_strokeDoneBtn);
        v->addLayout(row);
        
        connect(m_interactiveMode, &QCheckBox::toggled, this, &LearnDock::onInteractiveModeToggled);
        connect(m_strokeDoneBtn, &QPushButton::clicked, this, &LearnDock::onStrokeCompleted);
    }
    
    // Row 4: status
    {
        m_status = new QLabel(tr("No lesson loaded"), m_container);
        v->addWidget(m_status);
        
        m_strokeProgress = new QLabel(tr("Stroke - / -"), m_container);
        m_strokeProgress->setAlignment(Qt::AlignCenter);
        v->addWidget(m_strokeProgress);
    }

    // Make sure the dock actually shows our UI
    setWidget(m_container);

    // Enhanced styling and layout
    setMinimumHeight(250);
    m_container->setMinimumHeight(220);
    
    // Apply modern styling
    setStyleSheet(
        "QDockWidget::title { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #4a90e2, stop:1 #357abd); "
        "    color: white; "
        "    padding: 4px; "
        "    border-radius: 3px; "
        "} "
        "QPushButton { "
        "    border: 1px solid #ccc; "
        "    border-radius: 4px; "
        "    padding: 4px 8px; "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #f8f8f8, stop:1 #e8e8e8); "
        "} "
        "QPushButton:hover { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #e8f4fd, stop:1 #d0e8f8); "
        "    border-color: #4a90e2; "
        "} "
        "QPushButton:pressed { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #d0e8f8, stop:1 #b8ddf2); "
        "} "
        "QSlider::groove:horizontal { "
        "    border: 1px solid #bbb; "
        "    background: white; "
        "    height: 6px; "
        "    border-radius: 3px; "
        "} "
        "QSlider::handle:horizontal { "
        "    background: #4a90e2; "
        "    border: 1px solid #357abd; "
        "    width: 16px; "
        "    margin: -5px 0; "
        "    border-radius: 8px; "
        "} "
    );
}

void LearnDock::setDurationMs(qint64 ms) {
    m_durationMs = ms < 0 ? 0 : ms;
    m_pos->setRange(0, static_cast<int>(m_durationMs));
    m_posLabel->setText(QString("%1 / %2")
                            .arg(msText(m_pos->value()))
                            .arg(msText(m_durationMs)));
}

void LearnDock::setPositionMs(qint64 ms) {
    const int clamped = qBound(0, static_cast<int>(ms), m_pos->maximum());
    if (m_pos->value() != clamped)
        m_pos->setValue(clamped);
    m_posLabel->setText(QString("%1 / %2")
                            .arg(msText(clamped))
                            .arg(msText(m_durationMs)));
}

void LearnDock::setOpacity(int percent) {
    const int p = qBound(0, percent, 100);
    if (m_opacity->value() != p)
        m_opacity->setValue(p);
}

void LearnDock::setStatusText(const QString& text) {
    m_status->setText(text);
}

void LearnDock::onPlay() {
    emit playRequested();
}

void LearnDock::onPause() {
    emit pauseRequested();
}

void LearnDock::onSeek(int sliderValue) {
    emit seekRequested(static_cast<qint64>(sliderValue));
    setPositionMs(sliderValue);
}

void LearnDock::onOpacity(int percent) {
    emit opacityChanged(percent);
}

void LearnDock::onNextStroke() {
    emit nextStrokeRequested();
}

void LearnDock::onPreviousStroke() {
    emit previousStrokeRequested();
}

void LearnDock::setStrokeProgress(int current, int total) {
    if (total > 0) {
        m_strokeProgress->setText(tr("Stroke %1 / %2").arg(current + 1).arg(total));
    } else {
        m_strokeProgress->setText(tr("Stroke - / -"));
    }
}

void LearnDock::setWaitingForUser(bool waiting) {
    m_strokeDoneBtn->setEnabled(waiting);
    if (waiting) {
        m_status->setText(tr("Trace the ghost stroke, then click 'Stroke Done'"));
    } else {
        m_status->setText(tr("Ready for next stroke"));
    }
}

void LearnDock::onInteractiveModeToggled(bool checked) {
    emit interactiveModeChanged(checked);
    m_strokeDoneBtn->setVisible(checked);
}

void LearnDock::onStrokeCompleted() {
    emit userStrokeCompleted();
}

} // namespace docks