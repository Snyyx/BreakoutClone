# Breakout Clone

Simple breakout clone with a paddle, a ball and bricks using OpenGL.
The source is in `src/main.cpp`; the executable is named `OpenGLStarter.exe`.

## Build and run on Windows

From PowerShell in this folder:
Use run.ps1 to build and run on windows. It's a small powershell script so you don't have to fiddle around with cmake. (GPT made it I know nothing at all about powershell scripting.)

The scripts require CMake 3.24+ and a C/C++ compiler. 

After building, you can also launch `build/OpenGLStarter.exe` directly.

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

## Dependencies

- GLFW 3.4: window, context, and input. License: `vendor/glfw/LICENSE.md`.
- GLAD 0.1.36: OpenGL 3.3 core loader. License: `vendor/glad/LICENSE` and generated headers.
