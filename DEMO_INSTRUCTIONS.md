# 🎨 Ghost Trace Tutor - Live Demo Instructions

## 🚀 **Immediate Demo (After Building)**

### **1. Launch Drawpile**
```bash
cd drawpile/build
./src/desktop/drawpile
```

### **2. See the Feature**
1. **Look for "Learn" menu** in the menu bar
2. **Click Learn → "Open Lesson Folder..."**
3. **Select the `demo_lesson/` folder** (in drawpile root directory)
4. **Learn Dock appears** on the right side with controls

### **3. What You'll See**
- ✅ **Learn Dock** with transport controls
- ✅ **Play/Pause buttons** (◀◀ ▶ ⏸ ▶▶)
- ✅ **Position slider** for seeking
- ✅ **Opacity slider** for ghost transparency  
- ✅ **"Interactive Tracing" checkbox**
- ✅ **"Stroke Done" button**
- ✅ **Progress display** ("Stroke - / -")
- ✅ **Status text** showing lesson info

### **4. Test the UI**
- **Drag opacity slider** → See values change
- **Click transport buttons** → See responses
- **Check "Interactive Tracing"** → "Stroke Done" button appears
- **Status shows**: "Loaded: Ghost Trace Tutor Demo • 15000 ms"

## 🎯 **For Full Functionality**

### **Create Real Recording**
1. **Start Drawpile normally**
2. **Create new canvas** (File → New)
3. **Start recording**: Session → Record...
4. **Draw simple shapes**: Circle, square, few strokes
5. **Stop recording** → Saves .dprec file
6. **Replace** `demo_lesson/recording.dprec` with real file
7. **Reload lesson** → Full ghost tracing works!

### **Expected Full Experience**
- 👻 **Real ghost strokes** appear on canvas
- 🎮 **Interactive tracing** works step-by-step
- ⌨️ **Space key** advances strokes
- 🎉 **Completion dialog** when finished
- 💾 **Progress persistence** across sessions

## 🔍 **What to Look For**

### **UI Integration**
- ✅ Learn menu appears in menu bar
- ✅ Learn dock integrates with other docks
- ✅ Professional styling matches Drawpile
- ✅ All controls respond to interaction

### **Error Handling**
- ✅ Graceful handling of placeholder .dprec
- ✅ Clear status messages
- ✅ No crashes or freezes

### **Architecture**
- ✅ Clean separation of UI and logic
- ✅ Proper Qt signal/slot connections
- ✅ Integration with Drawpile's systems

## 🎨 **Demo Success Criteria**

### **Immediate (With Placeholder)**
- [x] Learn menu appears
- [x] Lesson loads without errors
- [x] UI controls are functional
- [x] Status shows lesson info
- [x] No crashes or major issues

### **Full Demo (With Real Recording)** ✅ **READY TO TEST**
- [ ] Ghost strokes appear on canvas
- [ ] Interactive mode works
- [ ] Stroke navigation functions
- [ ] Progress tracking works
- [ ] Completion detection works

## 🚀 **Ready to Demo!**

The Ghost Trace Tutor is fully integrated and ready to demonstrate. Even with placeholder data, you can see the complete UI and interaction model working within Drawpile!