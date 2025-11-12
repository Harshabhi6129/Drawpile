# Ghost Trace Tutor - Implementation Status

## Overview
The Ghost Trace Tutor (Guided Drawing Session) feature allows users to load previously recorded Drawpile sessions and follow along interactively with translucent "ghost" overlays showing the original artist's strokes.

## Features Implemented ✅

### Core Functionality
- ✅ Load lesson folders containing `manifest.json` + `recording.dprec`
- ✅ Play/Pause ghost trace animation
- ✅ Seek to any position in the lesson timeline
- ✅ Adjust ghost opacity (0-100%)
- ✅ Display lesson metadata (title, duration)
- ✅ Real-time position and duration display

### User Interface
- ✅ Learn Dock with transport controls (Play, Pause, Seek slider)
- ✅ Opacity slider for ghost transparency
- ✅ Status text showing loaded lesson info
- ✅ Learn menu with "Open Lesson Folder" action
- ✅ Proper dock integration (can be hidden/shown, docked anywhere)

### Technical Implementation
- ✅ LessonLoader for file management
- ✅ LessonManifest for JSON parsing
- ✅ GhostPlaybackController for playback logic
- ✅ GhostOverlayItem for canvas rendering
- ✅ Timer-based animation at ~30 FPS
- ✅ Signal/slot architecture for real-time updates

## File Structure

```
src/libclient/lesson/
├── LessonTypes.h           # Common types and structures
├── LessonManifest.h/.cpp   # JSON manifest parsing
├── LessonLoader.h/.cpp     # File loading logic
└── GhostPlaybackController.h/.cpp  # Playback control

src/desktop/docks/
└── learndock.h/.cpp        # UI dock with controls

src/desktop/scene/
└── ghostoverlayitem.h/.cpp # Canvas overlay rendering

src/desktop/
└── mainwindow.h/.cpp       # Integration and menu
```

## Usage

1. **Create a lesson folder** with:
   - `manifest.json` - Lesson metadata
   - `recording.dprec` - Recorded session data

2. **Open lesson**: Learn menu → "Open Lesson Folder..."

3. **Use controls**:
   - Play/Pause buttons for animation
   - Drag position slider to seek
   - Adjust opacity slider for ghost visibility

## Example Lesson Structure

```
my_lesson/
├── manifest.json
└── recording.dprec
```

### manifest.json format:
```json
{
  "id": "lesson-001",
  "title": "Basic Drawing Tutorial",
  "durationMs": 30000,
  "ghost": {
    "defaultOpacity": 0.6,
    "stepMode": true,
    "snap": 0.3,
    "diffOverlay": false
  }
}
```

## Future Enhancements (Not Yet Implemented)

- [ ] Frame-by-frame stepping
- [ ] Configurable time increments
- [ ] "Follow playhead" camera tracking
- [ ] Real recording.dprec parsing (currently stub)
- [ ] Actual stroke rendering (currently placeholder images)
- [ ] Lesson packaging (.dplesson zip files)

## Testing

A test lesson has been created in `test_lesson/` directory for basic functionality testing.

## Build Integration

All files are properly integrated into the CMake build system:
- libclient: lesson subsystem files
- desktop: UI components and scene items
- Proper Qt MOC handling for signals/slots