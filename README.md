# Insta360 Link Diagnostics (macOS arm64)

## Build Requirements
- macOS 13+
- Xcode Command Line Tools
- Qt 6.5+ (Core, Gui, Quick, Qml, Multimedia, Network)
- CMake 3.21+

## Building for Apple Silicon
```bash
mkdir build && cd build
cmake .. -DCMAKE_OSX_ARCHITECTURES=arm64
make -j$(sysctl -n hw.ncpu)
```

## NEON Optimization
This project is optimized for Apple Silicon using NEON SIMD instructions via `-march=armv8-a+neon`.
