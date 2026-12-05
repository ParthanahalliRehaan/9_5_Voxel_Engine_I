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
#include "Voxel/Application.h"
#include "Voxel/RootPoint.h"
#include "Voxel/Log.h"
// -------------------------------