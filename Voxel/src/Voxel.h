// To avoid multiple Inclusions of the same header file, we use #pragma once directive. 
// It is a non-standard but widely supported preprocessor directive that tells the compiler to include the header file only once during compilation. 
// This helps prevent issues such as redefinition errors and improves compilation speed.
#pragma once

// Compiler's header file section
#include <iostream>
// -------------------------------

// For Application class to incluce Whatever header files available in the Voxel Engine/Folder With ease.
// Instead of writing #include "Voxel/Core.h"... in each SandBox.cpp or Game.cpp we can #include "Voxel.h".
// Must Configure the include directories under general in C++ Settings of the project properties.
#include "Voxel/RootPoint.h"
// -------------------------------

// MSBUILD Notes Quick
/*
# **Quick Notes: C++ Build System**

| Component             | Responsibility                                                                                            |
| --------------------- | --------------------------------------------------------------------------------------------------------- |
| **MSBuild**           | Orchestrates the entire build process. Decides what to build and in what order.                           |
| `cl.exe`              | MSVC C++ compiler. Compiles `.cpp` translation units into `.obj` files.                                   |
| `link.exe`            | Linker. Resolves external symbol references using `.obj` files and libraries. Produces `.exe` or `.dll`.  |
| `lib.exe`             | Creates `.lib` libraries, including static libraries and import libraries.                                |
| **Post-build events** | Executes commands after a project builds successfully. Example: copying `Voxel.dll` beside `SandBox.exe`. |
| **Premake**           | Generates Visual Studio project files (`.vcxproj`) and solution files from `premake5.lua`.                |
| **Visual Studio**     | IDE. Provides the interface to configure, edit, build and debug projects.                                 |

## **Important build files**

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

## **Build pipeline**

**Premake**

Generates project configuration

**MSBuild**

Orchestrates the build

**cl.exe**

Source code → `.obj`

**link.exe**

`.obj` + libraries → `.exe` / `.dll`

**Post-build events**

Additional commands, e.g. copying DLLs

**Remember these four:**

- MSBuild = Coordinator
- CL.exe = Compiler
- Link.exe = Linker
- Post-build = Additional commands after building

That's your quick-reference sheet. Keep it handy! ⚙️
*/