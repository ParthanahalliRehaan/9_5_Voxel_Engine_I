
// To avoid multiple inclusions of the same header file, we use the #pragma once directive.
//
// It is a non-standard but widely supported preprocessor directive that tells the
// preprocessor to process this header only once within a single translation unit.
//
// This helps prevent issues such as redefinition errors and unnecessary repeated
// processing of the same header, which can also improve compilation speed.
//
// IMPORTANT:
// #pragma once works per translation unit, NOT across the entire project.
#pragma once


// Compiler's header file section
#include <iostream>
// -------------------------------


// For Application classes and other client-side files to include whatever
// header files are exposed through the Voxel Engine's main header with ease.
//
// Instead of writing:
//
//      #include "Voxel/Core.h"
//      #include "Voxel/Log.h"
//      #include "Voxel/Application.h"
//
// In every SandBox.cpp, Game.cpp, etc., we can simply write:
//
//      #include "Voxel.h"
//
// Voxel.h acts as a central header that includes the Engine's required headers.
//
// IMPORTANT:
// We must configure the include directories under:
// Project Properties -> C/C++ -> General -> Additional Include Directories
//
// This allows the compiler to locate headers using paths such as "Voxel/RootPoint.h".
#include "Voxel/RootPoint.h"
// -------------------------------


// ============================================================================
// MSBUILD NOTES QUICK
// ============================================================================

/*
# Quick Notes: C++ Build System

| Component             | Responsibility                                                                                            |
| --------------------- | --------------------------------------------------------------------------------------------------------- |
| **MSBuild**           | Orchestrates the entire build process. Decides what to build and in what order.                           |
| `cl.exe`              | MSVC C++ compiler. Compiles `.cpp` translation units into `.obj` files.                                   |
| `link.exe`            | Linker. Resolves external symbol references using `.obj` files and libraries. Produces `.exe` or `.dll`.  |
| `lib.exe`             | Creates `.lib` libraries, including static libraries and import libraries.                                |
| **Post-build events** | Executes commands after a project builds successfully. Example: copying `Voxel.dll` beside `SandBox.exe`. |
| **Premake**           | Generates Visual Studio project files (`.vcxproj`) and solution files from `premake5.lua`.                |
| **Visual Studio**     | IDE. Provides the interface to configure, edit, build and debug projects.                                 |


## Important build files

| File   | Purpose                              |
| ------ | ------------------------------------ |
| `.cpp` | C++ source file                      |
| `.h`   | Header file                          |
| `.obj` | Compiled object file                 |
| `.lib` | Static library or DLL import library |
| `.dll` | Dynamic-link library                 |
| `.exe` | Executable application               |
| `.pdb` | Debug symbols                        |
| `.ilk` | Incremental linking information      |


## Build pipeline


**1. Premake**

Generates Visual Studio project files and solution files from premake5.lua.

**2. MSBuild**

Orchestrates the build process using the generated project configurations.

**3. cl.exe (Compiler)**

Processes and compiles individual C++ translation units.

.cpp + included headers -> .obj

**4. link.exe (Linker)**

Combines object files and required libraries.

.obj + .lib + other dependencies -> .exe / .dll

**5. Post-build events**

Executes additional commands after a successful build.

Example:
Copying Voxel.dll into the Sandbox output directory so that SandBox.exe
can locate it when the application runs.


## Remember these four:

- MSBuild = Coordinator
- cl.exe = Compiler
- link.exe = Linker
- Post-build = Additional commands after building


## Additional understanding

- Premake generates project files; it does NOT compile the C++ code itself.
- Visual Studio provides the IDE and development environment.
- MSBuild executes the configured build process.
- cl.exe compiles source files into object files.
- link.exe resolves external symbols and produces executables or DLLs.
- lib.exe creates library files.
- A DLL contains compiled code that can be loaded dynamically at runtime.
- An import .lib helps the linker connect the client executable to symbols
  exported by a DLL.

That's your quick-reference sheet. Keep it handy! ⚙️

*/
