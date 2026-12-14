
#include "Voxel.h"

// The compiler and preprocessor only need the declarations exposed through Voxel.h.
// The actual implementations of the Engine functions are provided through Voxel.lib,
// which is linked to the Sandbox project.
//
// Think of Voxel.h as the interface between the Engine and the Client (Sandbox).
// The Sandbox knows WHAT functions and classes are available, but their implementations
// are compiled separately inside the Engine project.
//
// IMPORTANT:
// Do NOT define VOXEL_BUILD_DLL in the Sandbox project.
// VOXEL_BUILD_DLL should only be defined while building the Voxel Engine DLL.
// This determines whether VOXEL_API means dllexport or dllimport.


/*
    IMPORTANT UNDERSTANDING: WHERE DOES main() ACTUALLY BELONG?

    You placed the definition of main() inside a header belonging to the Engine.

    But where is that header included?
    Inside Voxel.h.

    And where is Voxel.h included?
    Inside SandBox.cpp.

    Therefore:

    1. The preprocessor processes the #include directives.
    2. The contents of the included headers become part of SandBox.cpp's
       translation unit (after preprocessing).
    3. Since main() is defined inside one of those headers, its definition
       becomes part of the Sandbox translation unit.
    4. It does NOT become part of the Engine translation unit merely because
       the header physically exists inside the Engine folder.

    REMEMBER:
    A translation unit is determined by the source file being compiled
    and the headers included into it, NOT by the physical folder in which
    those headers are stored.
*/


class SandBox : public Voxel::Application {
public:

    SandBox() {
        // Constructor implementation.
        // Called when a SandBox object is created.
    }

    virtual ~SandBox() {
        // Destructor implementation.
        // virtual ensures that deleting a SandBox object through
        // a Voxel::Application pointer calls the correct destructor.
    }

    void Run() override {
        // override tells the compiler that this function is intended
        // to override the virtual Run() function from Application.
        // The compiler produces an error if no matching virtual
        // function exists in the base class.

        std::cout << "SandBox is running!" << std::endl;
    }
};


// This function is DEFINED in the CLIENT (Sandbox), not in the Engine.
//
// The Engine declares this function in Application.h because it needs to know
// that the client will provide an implementation.
//
// The Engine's main() calls this function to obtain the client's Application.
//
// The actual implementation is supplied here by the Sandbox.
Voxel::Application* Voxel::CreateApplication() {
    return new SandBox();
}



// ============================================================================
// FINAL UNDERSTANDING: HOW THE PREPROCESSOR BUILDS THE TRANSLATION UNIT
// ============================================================================

/*
    When SandBox.cpp is ready to be compiled, the preprocessor runs first.

    It processes preprocessor directives such as:

        #include
        #define
        #ifdef
        #ifndef
        #else
        #endif
        #pragma once

    IMPORTANT:
    The preprocessor does not compile C++ code.
    Its job is to process preprocessor directives and produce the source
    code that will subsequently be compiled.

    For example:

        #include "Voxel.h"

    Tells the preprocessor to process the contents of Voxel.h at that location.

    This process continues recursively for the headers included by Voxel.h.

    So, conceptually, the final preprocessed output of SandBox.cpp will contain
    the contents of all the included headers, followed by the remaining
    code in SandBox.cpp.

    Let's understand this step by step.
*/


/*
    ========================================================================
    STEP 1: PREPROCESSOR LOADS Voxel.h
    ========================================================================

    The following is a simplified representation of what happens.

    #pragma once
    #include <iostream>

    #include "Voxel/RootPoint.h"

    -----------------------------------------------
    PREPROCESSOR LOADS Voxel/RootPoint.h HERE
    -----------------------------------------------

    #pragma once
    #include <iostream>

    #include "Log.h"
    #include "Application.h"

    #ifdef VOXEL_PLATFORM_WINDOWS

        extern Voxel::Application* Voxel::CreateApplication();

        int main(int argc, char* argv[]) {

            // Initialize the Voxel Log.
            Voxel::Log::Init();

            // Engine-side logger.
            VX_CORE_INFO("Voxel Engine initialized");

            // Client-side logger.
            VX_CLIENT_INFO("Sandbox application initialized");

            // Used to inspect the core logger directly.
            // std::cout << Voxel::Log::GetCoreLogger() << std::endl;


            // Basic Entry Point controlled by the Voxel Engine.

            // Calls the function implemented by the CLIENT (Sandbox).
            // Returns a pointer to an Application object.
            auto game = Voxel::CreateApplication();

            // Calls Run() on the returned Application pointer.
            // Since Run() is virtual, the overridden SandBox::Run()
            // implementation will execute.
            game->Run();

            // Deletes the dynamically allocated SandBox object.
            // The virtual destructor ensures proper destruction.
            delete game;
        }

    #else

        #error VOXEL_API Supports Windows for now!

    #endif


    -----------------------------------------------
    PREPROCESSOR LOADS Voxel/Log.h HERE
    -----------------------------------------------

    #pragma once

    #include <iostream>
    #include <memory>

    #include "Core.h"
    #include "spdlog/spdlog.h"


    namespace Voxel {

        class VOXEL_API Log {

            public:

                // Declaration of Init().
                // Its implementation is provided separately by the Engine.
                // The linker will resolve this function through Voxel.lib.
                static void Init();


                // Inline function.
                // Its implementation is already available in this header.
                // It returns a reference to the shared_ptr holding
                // the Core Logger.
                inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() {
                    return Log::s_CoreLogger;
                }


                // Returns a reference to the shared_ptr holding
                // the Client Logger.
                inline static std::shared_ptr<spdlog::logger>& GetClientLogger() {
                    return Log::s_ClientLogger;
                }


            private:

                // Static member declarations.
                // Their actual definitions are provided separately
                // in the Engine's source files.
                static std::shared_ptr<spdlog::logger> s_CoreLogger;

                static std::shared_ptr<spdlog::logger> s_ClientLogger;

        };

    }


    // CORE LOGGER MACROS
    // These macros call the corresponding functions on the Core Logger.

    #define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
    #define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
    #define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
    #define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
    #define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)


    // CLIENT LOGGER MACROS
    // These macros call the corresponding functions on the Client Logger.

    #define VX_CLIENT_TRACE(...)    ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
    #define VX_CLIENT_INFO(...)     ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
    #define VX_CLIENT_WARN(...)     ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
    #define VX_CLIENT_ERROR(...)    ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
    #define VX_CLIENT_CRITICAL(...) ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)


    // Application.h is included here.
    #include "Application.h"

    // The contents of Application.h are processed at this location.
    // If Application.h has already been processed in this translation unit,
    // #pragma once prevents its contents from being processed again.


    #ifdef VOXEL_PLATFORM_WINDOWS

        extern Voxel::Application* Voxel::CreateApplication();

        int main(int argc, char* argv[]) {

            Voxel::Log::Init();

            VX_CORE_INFO("Voxel Engine initialized");
            VX_CLIENT_INFO("Sandbox application initialized");

            // std::cout << Voxel::Log::GetCoreLogger() << std::endl;

            auto game = Voxel::CreateApplication();

            game->Run();

            delete game;
        }

    #else

        #error VOXEL_API Supports Windows for now!

    #endif


    -----------------------------------------------
    PREPROCESSOR LOADS Voxel/Application.h HERE
    -----------------------------------------------

    #pragma once

    #include "Core.h"


    namespace Voxel {

        class VOXEL_API Application {

            // Constructor and Destructor.
            //
            // Think about when to declare a constructor and destructor
            // as public or private.

            public:

                // Constructor declaration.
                Application();

                // Virtual destructor.
                // Reason: An Application object might actually be a derived
                // object such as SandBox.
                // Deleting it through an Application pointer must invoke
                // the derived class destructor as well.
                virtual ~Application();


                // Virtual member function.
                // The client can override this function in its own
                // Application-derived class.
                virtual void Run();

        };


        // This function is declared by the Engine,
        // but its definition is expected to be provided by the CLIENT.
        Application* CreateApplication();

    }


    // At this point, RootPoint.h has also included Core.h.
    //
    // But Core.h may already have been processed through Log.h.
    // Since Core.h uses #pragma once, it will NOT be processed again
    // within the same translation unit.
    //
    // This is how #pragma once prevents repeated inclusion of the same header.


    -----------------------------------------------
    PREPROCESSOR LOADS Voxel/Core.h HERE
    -----------------------------------------------

    #pragma once

    #include <iostream>
    #include <memory>


    #ifdef VOXEL_PLATFORM_WINDOWS

        #ifdef VOXEL_BUILD_DLL

            // ENGINE BUILD:
            //
            // When building the Voxel Engine DLL, VOXEL_BUILD_DLL is defined.
            //
            // __declspec(dllexport) tells Windows that the Engine is exporting
            // this class or its members from the DLL.
            //
            // This allows the Client to access the exported Engine functionality.
            #define VOXEL_API __declspec(dllexport)

        #else

            // CLIENT BUILD:
            //
            // When building the Sandbox project, VOXEL_BUILD_DLL is NOT defined.
            //
            // __declspec(dllimport) tells Windows that the functionality
            // is being imported from an external DLL.
            //
            // The Sandbox can therefore use the functionality exported
            // by the Voxel Engine.
            #define VOXEL_API __declspec(dllimport)

        #endif

    #else

        #error VOXEL_API Supports Windows for now!

    #endif


    #include "spdlog/spdlog.h"


    namespace Voxel {

        class VOXEL_API Log {

            public:

                // NEEDS DEFINITION:
                //
                // Init() is only declared here.
                // Its implementation is present in a separate Engine source file.
                //
                // The compiler knows that this function exists and knows its
                // signature, but the linker must find its actual definition.
                //
                // The Engine's implementation is supplied through the
                // compiled Engine library.
                static void Init();


                // DOES NOT NEED A SEPARATE DEFINITION:
                //
                // This function is defined directly inside the class.
                // Therefore, it is implicitly inline.
                //
                // Its implementation is already available to the compiler
                // through this header.
                //
                // It returns a reference to the shared_ptr, not a copy.
                inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() {
                    return Log::s_CoreLogger;
                }


                inline static std::shared_ptr<spdlog::logger>& GetClientLogger() {
                    return Log::s_ClientLogger;
                }


            private:

                // NEEDS DEFINITION:
                //
                // These are static data member declarations.
                //
                // They belong to the Log class itself, not to individual
                // Log objects.
                //
                // A declaration tells the compiler that these members exist.
                // Their actual storage and definitions must be provided
                // in a source file.
                //
                // The linker resolves the references to these definitions
                // from the compiled Engine library.
                static std::shared_ptr<spdlog::logger> s_CoreLogger;

                static std::shared_ptr<spdlog::logger> s_ClientLogger;

        };

    }


    // CORE LOGGING MACROS

    #define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
    #define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
    #define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
    #define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
    #define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)


    // CLIENT LOGGING MACROS

    #define VX_CLIENT_TRACE(...)    ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
    #define VX_CLIENT_INFO(...)     ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
    #define VX_CLIENT_WARN(...)     ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
    #define VX_CLIENT_ERROR(...)    ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
    #define VX_CLIENT_CRITICAL(...) ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)



    // ========================================================================
    // APPLICATION.H CONTENT
    // ========================================================================

    #pragma once

    #include "Core.h"


    namespace Voxel {

        class VOXEL_API Application {

            // Constructor and Destructor.
            // Think about when to declare a constructor and destructor
            // as public or private.

            public:

                Application();              // Needs definition in Engine.

                // Virtual... Reason?
                virtual ~Application();     // Needs definition in Engine.

                // Member function to test the Application class.
                virtual void Run();         // Can be overridden by Sandbox.

        };


        // To be defined in CLIENT!
        //
        // This is a declaration in the Engine header.
        // The actual implementation is provided in SandBox.cpp.
        Application* CreateApplication();

    }



    // ========================================================================
    // ROOTPOINT.H CONTENT: ENTRY POINT
    // ========================================================================

    #ifdef VOXEL_PLATFORM_WINDOWS

        // Function declaration.
        //
        // The Engine expects the Client to provide this function.
        // extern indicates that the function has external linkage.
        extern Voxel::Application* Voxel::CreateApplication();


        // The actual entry point of the application.
        //
        // IMPORTANT:
        // Although this code is written inside an Engine header,
        // this definition becomes part of the Sandbox translation unit
        // because RootPoint.h is included through Voxel.h in SandBox.cpp.

        int main(int argc, char* argv[]) {

            // Initialize the Voxel Log.
            Voxel::Log::Init();

            VX_CORE_INFO("Voxel Engine initialized");

            VX_CLIENT_INFO("Sandbox application initialized");

            // std::cout << Voxel::Log::GetCoreLogger() << std::endl;


            // Basic Entry Point controlled from the Engine's end!

            // Calls the function implemented by the Client.
            auto game = Voxel::CreateApplication();

            // Executes the virtual Run() function.
            // Runtime polymorphism ensures SandBox::Run() executes.
            game->Run();

            // Frees the dynamically allocated object.
            delete game;

        }

    #else

        #error VOXEL_API Supports Windows for now!

    #endif



    // ========================================================================
    // STEP 2: CORE.H IS NOT LOADED AGAIN
    // ========================================================================

    // When Application.h includes Core.h, the preprocessor encounters:

    #pragma once

    // But Core.h was already processed earlier in this translation unit.
    //
    // Therefore, its contents are skipped.
    //
    // IMPORTANT:
    // #pragma once prevents multiple processing of the same header
    // within a single translation unit.
    //
    // It does NOT mean that the header can never be included again
    // in another translation unit.
    //
    // For example, another .cpp file can independently include Core.h
    // and have its own processed copy.



    // ========================================================================
    // STEP 3: SANDBOX CODE IS ADDED
    // ========================================================================

    // After the included headers have been processed, the remaining
    // contents of SandBox.cpp are also part of the translation unit.


    class SandBox : public Voxel::Application {

        public:

            SandBox() {
                // Constructor implementation.
            }

            virtual ~SandBox() {
                // Destructor implementation.
            }

            void Run() override {

                // This is the implementation that will execute when
                // main() calls game->Run().
                std::cout << "SandBox is running!" << std::endl;

            }

    };


    // Client-side implementation of the function declared in Application.h.
    Voxel::Application* Voxel::CreateApplication() {

        // Dynamically creates a SandBox object.
        // Returns its address as an Application pointer.
        //
        // This is possible because SandBox publicly inherits Application.
        return new SandBox();

    }

*/
