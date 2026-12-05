# QUARMI

A C++ **Swiss Army Knife** for medical imaging.

Formats:
- DICOM
- NIfTI

Goals:
- fast native desktop app
- cross-platform (Windows / Linux / macOS)
- viewer, converter, metadata inspector
- future AI inference hooks

Build:

```bash
cmake -G Ninja -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

#### Running Locally
Launch the app with `./build/quarmi`. Optionally, prefix this with `QT_QPA_PLATFORM=xcb`
to quiet Mesa/EGL warnings, and `XCURSOR_SIZE=5` to reduce cursor size.

Make the cursor size persistent across WSL sessions with this:

```bash
echo 'export XCURSOR_SIZE=5' >> ~/.bashrc
echo 'xrdb -merge ~/.Xresources 2>/dev/null' >> ~/.bashrc
source ~/.bashrc
```

Clear old build folders with `rm -rf build`.

### Retrospective