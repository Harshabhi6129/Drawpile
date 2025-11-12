#include "ToolSynchronizer.h"
#include "libclient/canvas/paintengine.h"
#include "libclient/tools/toolcontroller.h"
#include <QDebug>

using namespace gt;

ToolSynchronizer::ToolSynchronizer(QObject* parent) : QObject(parent) {}

void ToolSynchronizer::setPaintEngine(canvas::PaintEngine* engine) {
    m_paintEngine = engine;
}

void ToolSynchronizer::setToolController(tools::ToolController* controller) {
    m_toolController = controller;
}

ToolState ToolSynchronizer::getCurrentToolState() const {
    ToolState state;
    
    if (!m_paintEngine) {
        return state;
    }
    
    // For now, return a basic tool state
    // In a full implementation, we'd extract this from the recording events
    state.toolName = "brush";
    state.color = QColor(0, 0, 0); // Black
    state.brushSize = 5.0f;
    state.layerId = 1;
    
    return state;
}

void ToolSynchronizer::applyToolState(const ToolState& state) {
    if (!m_enabled || !m_toolController) {
        return;
    }
    
    // Check if state changed to avoid unnecessary updates
    if (state.toolName == m_lastState.toolName && 
        state.color == m_lastState.color &&
        qAbs(state.brushSize - m_lastState.brushSize) < 0.1f) {
        return;
    }
    
    m_lastState = state;
    
    // Apply tool changes
    if (state.color != m_lastState.color) {
        emit colorChanged(state.color);
    }
    
    if (qAbs(state.brushSize - m_lastState.brushSize) >= 0.1f) {
        emit brushSizeChanged(state.brushSize);
    }
    
    if (state.toolName != m_lastState.toolName) {
        emit toolChanged(state.toolName);
    }
    
    qDebug() << "Applied tool state:" << state.toolName << state.color << state.brushSize;
}