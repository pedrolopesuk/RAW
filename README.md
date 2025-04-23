Here’s a complete and professional `README.md` for your RAW synth plugin project, focused on clean setup from clone to build and test.

---

## ✅ `README.md`

```markdown
# RAW Synth Plugin

**RAW** is a custom-built software synthesizer VST3 plugin developed with C++ and JUCE. It features multiple oscillators (saw, square, sub, noise), MIDI input, real-time audio rendering, and a custom GUI mixer for waveform blending.

---

## 📦 Features

- VST3 Synth plugin
- 2 main oscillators + 1 sub + 1 noise oscillator
- MIDI pitch input
- Custom GUI with gain sliders per oscillator
- JUCE DSP engine
- Built with CMake and JUCE

---

## 🧰 Requirements

- **Windows** (x64)
- [Visual Studio 2019 or newer](https://visualstudio.microsoft.com/vs/) (C++ Desktop Tools)
- **CMake** ≥ 3.15
- **Git**
- **JUCE** (included via Git submodule or manually)

---

## 🔧 Setup Instructions

### 1. Clone the repo

```bash
git clone --recurse-submodules https://github.com/pedrolopesuk/RAW.git
cd RAW
```

> If you forgot `--recurse-submodules`:

```bash
git submodule update --init --recursive
```

---

### 2. Open `x64 Native Tools Command Prompt for VS`

Start Menu → Visual Studio → **x64 Native Tools Command Prompt**

Then:

```bash
cd RAW
mkdir build_x64
cd build_x64
cmake .. -A x64 -DJUCE_ENABLE_MODULE_SOURCE_DISCOVERY=ON
cmake --build . --config Release
cmake --build . --config Debug
```

---

### 3. Install the plugin

After build, copy the generated VST3 to your system plugin folder:

```powershell
Copy-Item `
  "RAW_artefacts\Release\VST3\RAW.vst3" `
  "C:\Program Files\Common Files\VST3\" `
  -Recurse -Force
```

---

### 4. Test in your DAW

- Launch Ableton Live / FL Studio / REAPER
- Enable VST3 scanning if needed
- Insert **RAW** as a VST3 Instrument
- Play MIDI notes to hear output

---

## 📁 Folder Structure

```
RAW/
├── Plugin/                  # Source files: PluginProcessor, Editor, Oscillator, etc.
├── JUCE/                    # JUCE framework (as submodule or manually cloned)
├── build_x64/               # Build output (ignored in git)
├── CMakeLists.txt           # Build configuration
├── README.md
└── .gitignore
```

---

## 🧼 Clean Build Instructions

If switching from 32-bit to 64-bit or changing architecture:

```bash
# from project root
rd /s /q build
mkdir build_x64
cd build_x64
cmake .. -A x64 -DJUCE_ENABLE_MODULE_SOURCE_DISCOVERY=ON
cmake --build . --config Release
```

---

## 🤝 License

MIT or custom license. Add your licensing information here.

---

## 👤 Author

**Pedro Lopes Queiroz**  
[github.com/yourusername](https://github.com/yourusername)  
```
