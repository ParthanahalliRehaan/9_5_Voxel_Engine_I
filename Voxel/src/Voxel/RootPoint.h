
#pragma once

#include "Log.h"
#include "Application.h"


#ifdef VOXEL_PLATFORM_WINDOWS

    // extern tells the compiler that a function named CreateApplication()
    // exists in the Voxel namespace and has external linkage.
    //
    // IMPORTANT:
    // This function is DECLARED by the Engine but DEFINED by the CLIENT
    // (Sandbox application).
    //
    // The Engine does not provide the implementation.
    // The Client provides it in SandBox.cpp.
    //
    // This allows the Engine to call a function whose implementation
    // is supplied by the application using the Engine.

    extern Voxel::Application* Voxel::CreateApplication();


    // The compiler produces machine code for the function call and records
    // the external symbol it needs.
    //
    // It does NOT need to know the final memory address of the function yet.
    //
    // The linker will resolve this external symbol by locating its definition
    // in the object files provided during linking.
    //
    // This is called an EXTERNAL SYMBOL REFERENCE.


    /*
        IMPORTANT: DECLARATION vs DEFINITION vs LINKING

        - A declaration tells the compiler about a function.
          It provides information such as the function's name, return type,
          parameters and namespace.

        - A definition provides the actual implementation of the function.
          It tells the compiler what the function does.

        - The compiler generates object code and records external symbol
          references when a required implementation is not available locally.

        - The linker connects those references to their corresponding
          definitions.

        In our case:

        Declaration:
            Voxel::Application* Voxel::CreateApplication();

        Definition:
            Voxel::Application* Voxel::CreateApplication() {
                return new SandBox();
            }

        The declaration is available to the Engine.
        The definition is provided by the Client.

        Therefore, the Engine can call the Client's function without
        knowing the actual implementation of the Sandbox class.
    */


    // ========================================================================
    // APPLICATION ENTRY POINT
    // ========================================================================

    // This is the actual entry point of the application.
    //
    // IMPORTANT:
    // Although main() is defined inside a header belonging to the Engine,
    // its definition becomes part of the translation unit that includes
    // this header.
    //
    // Since SandBox.cpp includes Voxel.h, and Voxel.h includes RootPoint.h,
    // main() becomes part of the Sandbox translation unit.
    //
    // The Engine controls the entry point, while the Client provides
    // the actual Application implementation.

    int main(int argc, char* argv[]) {

        // Initialize the Voxel Logger.
        //
        // Init() is declared in Log.h and its implementation is provided
        // separately by the Engine.
        //
        // The linker resolves this external function reference.
        Voxel::Log::Init();


        // Log an informational message using the Engine's Core Logger.
        VX_CORE_INFO("Voxel Engine initialized");


        // Log an informational message using the Client Logger.
        VX_CLIENT_INFO("Sandbox application initialized");


        // Used to inspect the Core Logger directly.
        // std::cout << Voxel::Log::GetCoreLogger() << std::endl;


        // ====================================================================
        // CREATING THE CLIENT APPLICATION
        // ====================================================================

        // Basic Entry Point that is being controlled from the Voxel Engine's end!


        // Calls the CreateApplication() function implemented by the CLIENT.
        //
        // The function returns a Voxel::Application pointer.
        //
        // Inside SandBox.cpp, the implementation is:
        //
        // Voxel::Application* Voxel::CreateApplication() {
        //     return new SandBox();
        // }
        //
        // Therefore, the returned pointer actually points to a SandBox object.
        //
        // auto automatically deduces the return type:
        // Voxel::Application*

        auto game = Voxel::CreateApplication();


        // Calls the virtual Run() function through the Application pointer.
        //
        // Since Run() is virtual, C++ uses runtime polymorphism to determine
        // which implementation should execute.
        //
        // The actual object is SandBox, so SandBox::Run() executes instead
        // of Application::Run().
        game->Run();


        // Deletes the dynamically allocated application object.
        //
        // Since Application has a virtual destructor, deleting the derived
        // SandBox object through an Application pointer correctly invokes
        // the SandBox destructor first and then the Application destructor.
        //
        // This releases the dynamically allocated object and its resources.
        delete game;

    }


#else

    // If the platform is not Windows, compilation stops with this error.
    //
    // Currently, the Voxel Engine supports Windows only.
    #error VOXEL_API Supports Windows for now!

#endif
