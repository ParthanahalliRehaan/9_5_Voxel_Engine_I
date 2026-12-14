// Core.h

#pragma once

// ============================================================
// VOXEL_API: DLL EXPORT / IMPORT
// ============================================================
//
// IMPORTANT:
// Define these macros in Visual Studio:
//
// Project Properties -> C/C++ -> Preprocessor -> Preprocessor Definitions
//
// VOXEL_PLATFORM_WINDOWS
// VOXEL_BUILD_DLL
//
// VOXEL_PLATFORM_WINDOWS:
// Identifies that we are compiling the project on Windows.
//
// VOXEL_BUILD_DLL:
// Identifies that we are currently building the Voxel DLL itself.
//
// IMPORTANT:
// VOXEL_BUILD_DLL should ONLY be defined in the Voxel Engine
// project, NOT in the Sandbox application project.
//
// ============================================================

#ifdef VOXEL_PLATFORM_WINDOWS
    #ifdef VOXEL_BUILD_DLL
        // We are BUILDING the Voxel DLL.
        // Export the functions/classes so other projects can use them.
        #define VOXEL_API __declspec(dllexport)
    #else
        // We are USING the Voxel DLL.
        // Import the functions/classes exported by the Voxel DLL.
        #define VOXEL_API __declspec(dllimport)
    #endif
#else
    // Currently, Voxel supports Windows platforms only.
    #error VOXEL_API Supports Windows for now!
#endif


// ============================================================
// DOUBTS AND NOTES
// ============================================================

/*
1. What's a Preprocessor?

    The preprocessor is a stage that runs before the actual
    compilation process.

    It handles preprocessor directives such as:

        #include
        #define
        #ifdef
        #ifndef
        #endif

    For example:

        #define PI 3.14

    Whenever the preprocessor encounters PI, it replaces it
    with 3.14 in the source code.

    Similarly, #ifdef checks whether a macro has been defined.


2. How does the compiler know the values of
   VOXEL_PLATFORM_WINDOWS and VOXEL_BUILD_DLL?

    We define these macros in Visual Studio:

        Project Properties
            -> C/C++
                -> Preprocessor
                    -> Preprocessor Definitions

    Visual Studio passes these definitions to the compiler
    through the /D compiler option.

    For example:

        /D VOXEL_PLATFORM_WINDOWS
        /D VOXEL_BUILD_DLL

    The /D option tells the preprocessor to define these macros.

    A macro defined without an explicit replacement value
    is treated as having the value 1.

    Therefore:

        #define VOXEL_BUILD_DLL

    Is effectively equivalent to:

        #define VOXEL_BUILD_DLL 1

    Now consider:

        #ifdef VOXEL_BUILD_DLL

    This checks whether VOXEL_BUILD_DLL is defined.
    It does NOT check whether its value is 1.

    Since the macro is defined, the condition is TRUE.

    Therefore:

        #define VOXEL_API __declspec(dllexport)

    Gets selected.

    IMPORTANT:
    #ifdef checks whether a macro exists.
    #if checks its numerical value.


3. Why shouldn't we define VOXEL_BUILD_DLL
   in the Sandbox application project?

    Because the Sandbox project is NOT building the Voxel DLL.

    It is simply USING the Voxel DLL.

    Let's understand this through two projects:

    PROJECT 1: VOXEL ENGINE

        VOXEL_PLATFORM_WINDOWS
        VOXEL_BUILD_DLL

        VOXEL_API becomes:

            __declspec(dllexport)

        This tells the compiler to export the symbols
        that belong to the Voxel DLL.

    PROJECT 2: SANDBOX APPLICATION

        VOXEL_PLATFORM_WINDOWS

        VOXEL_BUILD_DLL is NOT defined.

        VOXEL_API becomes:

            __declspec(dllimport)

        This tells the compiler that the symbols are
        provided by an external DLL.

    What happens if we define VOXEL_BUILD_DLL in Sandbox?

        VOXEL_API becomes __declspec(dllexport).

        Now Sandbox is incorrectly treating itself as
        the project exporting the Voxel DLL symbols.

        This can cause linking problems because the
        application is supposed to IMPORT those symbols,
        not EXPORT them.


4. Does the compiler compile .h or .hpp files into .obj files?

    NO.

    Header files are generally not compiled independently
    into .obj files.

    Instead, they are included into source files using #include.

    Example:

        // Log.h

        class Log
        {
        public:
            static void Init();
        };

        // Log.cpp

        #include "Log.h"

        void Log::Init()
        {
            // Implementation
        }

    When Log.cpp is compiled:

        1. The preprocessor processes Log.h through #include.
        2. The compiler compiles the resulting translation unit.
        3. An object file (Log.obj) is generated.

    IMPORTANT:

    Header files can contain definitions too.

    For example, inline functions and templates are commonly
    defined in header files.

    Their code is processed as part of the translation unit
    that includes them.


5. How does a Linking Issue arise?

    The compiler compiles individual translation units
    separately and generates .obj files.

    However, one .obj file might depend on a symbol that
    is defined in another .obj file or library.

    The linker connects these references with their
    corresponding definitions.

    If it cannot find a required definition, we get
    a linking error.

*/


// ============================================================
// SYMBOLS AND EXTERN
// ============================================================

/*
Let's keep this extremely simple.

There are two concepts:

    1. Symbol
    2. Extern


1. SYMBOLS: QUICK NOTES

    A symbol is an identifier that the compiler and linker
    use to refer to entities in a program.

    Examples:

        Function: Run()
        Variable: health
        Class: Application

    An external symbol reference means that the current
    object file needs a definition that is provided elsewhere.


2. WHAT DOES extern ACTUALLY DO?

    Imagine we have two files:


    x.cpp
    --------------------------------------------------------

        extern float y;

        void Run();

        int main()
        {
            y = 10.5f;
            Run();
        }


    y.cpp
    --------------------------------------------------------

        float y = 5.0f;

        void Run()
        {
            // Function implementation
        }


    WHAT HAPPENS?

    1. In x.cpp:

        extern float y;

       Tells the compiler that y is a variable defined elsewhere.

       void Run();

       Declares that the function Run() exists.

       For functions, external linkage is the default,
       so writing extern is unnecessary in this case.


    2. In y.cpp:

        float y = 5.0f;

       Defines the variable y and allocates storage for it.

        void Run() {}

       Defines the function Run().


    3. The compiler compiles both source files separately.

        x.cpp -> x.obj
        y.cpp -> y.obj


    4. x.obj contains external references to:

        y
        Run()


    5. y.obj contains definitions of:

        y
        Run()


    6. The linker matches the references with their definitions.

        x.obj --------------+
                            |
                            | LINKER
                            |
        y.obj --------------+

        Successfully linked!


    WHAT IF WE DON'T DEFINE Run() OR y?

    If the linker cannot find their definitions,
    it reports an unresolved external symbol error.

    Example:

        LNK2001: unresolved external symbol


    REMEMBER:

        extern float y;
            = Declaration of a variable defined elsewhere.

        float y = 5.0f;
            = Definition of a variable.

        void Run();
            = Function declaration.
              External linkage is implicit.

        void Run() {}
            = Function definition.

    THE MAIN IDEA:

        The compiler trusts the declaration.

        The linker checks whether the actual definition exists.

*/


// ============================================================
// MY LEARNING FROM THE CHERNO LOGGING VIDEO
// ============================================================

/*
VIDEO:
https://www.youtube.com/watch?v=dZr-53LAlOw&list=PLlrATfBNZ98dC-V-N3m0Go4deliWHPFwT&index=6


I learnt that VOXEL_BUILD_DLL must NOT be defined in the
Sandbox project.

Let's understand why.

The Voxel Engine project defines:

    VOXEL_PLATFORM_WINDOWS
    VOXEL_BUILD_DLL

Therefore:

    VOXEL_API = __declspec(dllexport)

The Sandbox project defines:

    VOXEL_PLATFORM_WINDOWS

But it does NOT define:

    VOXEL_BUILD_DLL

Therefore:

    VOXEL_API = __declspec(dllimport)


WHAT HAPPENS IF WE INCORRECTLY DEFINE VOXEL_BUILD_DLL
IN THE SANDBOX PROJECT?

The preprocessor sees:

    /D VOXEL_BUILD_DLL

Therefore, #ifdef VOXEL_BUILD_DLL becomes TRUE.

Consequently:

    VOXEL_API = __declspec(dllexport)

Sandbox now treats the Voxel Engine symbols as symbols
that it should export rather than import.

This can result in linking problems.


THE LINKING ERROR I ENCOUNTERED:

    Sandbox.obj : error LNK2001:
    unresolved external symbol
    "private: static class std::shared_ptr<class spdlog::logger>
    Voxel::Log::s_CoreLogger"

    Sandbox.obj : error LNK2001:
    unresolved external symbol
    "private: static class std::shared_ptr<class spdlog::logger>
    Voxel::Log::s_ClientLogger"


UNDERSTANDING THE ERROR:

    Log::s_CoreLogger and Log::s_ClientLogger are static
    data members of the Log class.

    Their declarations exist in the header, but their
    definitions must exist in a source file.

    For example:

        // Log.h

        class VOXEL_API Log
        {
        private:
            static std::shared_ptr<spdlog::logger> s_CoreLogger;
            static std::shared_ptr<spdlog::logger> s_ClientLogger;
        };


        // Log.cpp

        std::shared_ptr<spdlog::logger> Log::s_CoreLogger;
        std::shared_ptr<spdlog::logger> Log::s_ClientLogger;


    The linker needs to find these definitions.

    If the symbols are not correctly exported/imported,
    or their definitions are missing from the linked
    object files or DLL, linking can fail.

    IMPORTANT:

    The LNK2001 error itself does NOT automatically mean
    that VOXEL_BUILD_DLL was defined incorrectly.

    It means the linker could not resolve the requested
    symbol.

    Incorrect DLL import/export configuration is one
    possible cause. Missing definitions and missing
    object files or libraries are other possible causes.


FINAL TAKEAWAY:

    VOXEL_BUILD_DLL:

        Voxel Engine  -> Defined
        Sandbox       -> NOT Defined

    VOXEL_API:

        Voxel Engine  -> __declspec(dllexport)
        Sandbox       -> __declspec(dllimport)

    EXPORT = Making symbols available to other modules.

    IMPORT = Using symbols provided by another module.

*/
