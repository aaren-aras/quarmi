# QUARMI
A cross-platform desktop utility for viewing, converting, and inspecting the metadata 
of medical images in DICOM (`.dcm`) and NIfTI (`.nii`, `.nii.gz`) formats.

### Prerequisites

### Setup

#### Installing Prerequisites
Inside a **WSL 2** terminal, install **Qt 6**, **CMake**, **Ninja**, `build-essential`,
and other required dependencies *(this'll definitely grow with time)*:

```bash
sudo apt update && sudo apt install -y \
  qt6-base-dev \
  cmake \
  ninja-build \
  build-essential \
  dcm2niix
```

Then, configure the `build/` directory and compile the project executable:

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