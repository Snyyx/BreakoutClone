# Breakout Clone

A C++17 / OpenGL 3.3 project, currently displaying a movable cyan paddle.
Use **A/D** or **Left/Right** to move and **Escape** to quit.
The source is in `src/main.cpp`; the executable is named `OpenGLStarter.exe`.

## Build and run on Windows

From PowerShell in this folder:

```powershell
.\run.ps1
```

This configures CMake, builds the project, and launches it. To build only:

```powershell
.\build.ps1
```

Both scripts accept `-Configuration Release` (the default is Debug). They resolve
paths relative to the scripts, so they also work when called from another folder.
They recreate CMake's cache on every configuration to discard paths left over
after moving the project. Build outputs remain in `build/`.

The scripts require CMake 3.24+ and a C/C++ compiler. On this machine they use
MinGW GCC from PATH and `tmp/tools/ninja.exe`. Keep that Ninja executable unless
you install Ninja on PATH. If MinGW/Ninja are unavailable, CMake uses its default
generator (normally Visual Studio on Windows, which requires its C++ tools).

If PowerShell blocks local scripts, use this invocation for the current run:

```powershell
powershell -ExecutionPolicy Bypass -File .\run.ps1
```

After building, you can also launch `build/OpenGLStarter.exe` directly.

## Manual build / other platforms

CMake 3.20+ is sufficient for manual builds. Always configure a **new build
directory** after moving the project; an existing CMake cache contains absolute
paths to its original location.

For Visual Studio on Windows:

```powershell
cmake -S . -B build-vs
cmake --build build-vs --config Debug
.\build-vs\Debug\OpenGLStarter.exe
```

For Linux/macOS:

```sh
cmake -S . -B build-native -DCMAKE_BUILD_TYPE=Debug
cmake --build build-native
./build-native/OpenGLStarter
```

The graphics driver must support OpenGL 3.3. GLFW and generated GLAD sources
are bundled, so building needs no package downloads. Linux additionally needs
development packages for GLFW's X11/Wayland backends; macOS needs Xcode
command-line tools. Shaders are embedded, so no runtime assets need copying.

You can also open this folder as a CMake project in CLion or Visual Studio.

## Dependencies

- GLFW 3.4: window, context, and input. License: `vendor/glfw/LICENSE.md`.
- GLAD 0.1.36: OpenGL 3.3 core loader. License: `vendor/glad/LICENSE` and generated headers.
