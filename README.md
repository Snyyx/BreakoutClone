# OpenGL Starter

A small C++17 / OpenGL 3.3 core project: a cyan square on a dark background.
Resize the window freely; the square keeps its proportions. Escape quits.

## Run on this machine

The Debug build is already prepared. From PowerShell in this folder:

```powershell
cmake --build build
.\build\OpenGLStarter.exe
```

You can also open this folder as a CMake project in CLion or Visual Studio.

## Start coding

Everything you edit initially is in `src/main.cpp`:

- **UPDATE** in the main loop is where game logic goes. `deltaTime` is elapsed seconds, capped at 0.1 after pauses.
- **DRAW** is where rendering goes.
- `vertices` controls the square's shape and size.
- `fragmentSource` controls its color; `vertexSource` positions it.
- Query input with `glfwGetKey(window, GLFW_KEY_W)` (or other GLFW keys).

The square uses two indexed triangles, a VAO/VBO/EBO, and small embedded shaders.
Shaders are embedded so the executable runs from any working directory.
Window creation, function loading, VSync, resize handling, shader error reporting,
and shutdown are already wired up.

## Fresh build elsewhere

Install CMake 3.20+ and a C/C++ compiler. The graphics driver must support
OpenGL 3.3. GLFW and generated GLAD sources are bundled; no package manager,
Python, or network access is needed to build.

For Visual Studio on Windows:

```powershell
cmake -S . -B build-vs
cmake --build build-vs --config Debug
.\build-vs\Debug\OpenGLStarter.exe
```

For Ninja or Make on Linux/macOS:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/OpenGLStarter
```

Linux also requires the development packages for GLFW's X11/Wayland backends
(see the [GLFW build guide](https://www.glfw.org/docs/3.4/compile.html)).
macOS requires the Xcode command-line tools.

For a hidden GPU rendering check, run the executable with `--smoke-test`.
It checks the rendered center/background pixels and OpenGL errors, then exits.

## Dependencies

- [GLFW 3.4](https://www.glfw.org/docs/3.4/quick.html): window, context, input. License: `vendor/glfw/LICENSE.md`.
- [GLAD 0.1.36](https://github.com/Dav1dde/glad/tree/v0.1.36): generated OpenGL 3.3 core loader, no extensions. License: `vendor/glad/LICENSE` and generated file headers.

`tmp/` contains ignored setup downloads and the local Ninja executable used by
this machine's build. Keep `tmp/tools/ninja.exe` while using the existing build
directory. Other machines can use their own CMake generator/build tool.
