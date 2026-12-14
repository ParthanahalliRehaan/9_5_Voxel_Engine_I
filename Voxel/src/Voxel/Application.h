
#pragma once

// Includes Core.h to access the Engine's core definitions.
//
// Core.h provides:
// - VOXEL_API: DLL import/export macro.
// - Platform-specific preprocessor definitions.
// - Other common Engine-level declarations.
#include "Core.h"


namespace Voxel {

    // VOXEL_API determines whether the Application class is being exported
    // from the Engine DLL or imported by the Client application.
    //
    // ENGINE BUILD:
    // VOXEL_BUILD_DLL is defined.
    // VOXEL_API becomes __declspec(dllexport).
    //
    // CLIENT BUILD:
    // VOXEL_BUILD_DLL is NOT defined.
    // VOXEL_API becomes __declspec(dllimport).
    class VOXEL_API Application {

        // Constructor and Destructor.
        //
        // Think about when to declare a constructor and destructor
        // as public or private.
        //
        // PUBLIC:
        // Allows the Client to create objects of this class or its derived
        // classes, depending on the constructor's accessibility.

    public:

        // Constructor declaration.
        //
        // Its implementation is provided separately in Application.cpp.
        //
        // This constructor is called when an Application object
        // is created.
        Application();


        // VIRTUAL DESTRUCTOR... REASON?
        //
        // Imagine the Client creates a SandBox object:
        //
        //      class SandBox : public Voxel::Application {
        //          ...
        //      };
        //
        //      Voxel::Application* game = new SandBox();
        //
        // Here, the pointer type is Application*, but the actual
        // dynamically allocated object is SandBox.
        //
        // Now imagine:
        //
        //      delete game;
        //
        // If the base class destructor is NOT virtual, deleting a
        // derived object through a base-class pointer results in
        // undefined behavior.
        //
        // By making the destructor virtual, C++ ensures that the
        // derived class destructor is called first, followed by
        // the base class destructor.
        //
        // Destruction order:
        //
        //      SandBox::~SandBox()
        //              |
        //              v
        //      Application::~Application()
        //
        // This is especially important when using polymorphism
        // and dynamically allocated derived objects.
        virtual ~Application();


        // MEMBER FUNCTION TO TEST THE APPLICATION CLASS.
        //
        // virtual:
        // Allows derived classes to override this function.
        //
        // For example, SandBox can provide its own implementation:
        //
        //      void Run() override {
        //          std::cout << "Sandbox is running!";
        //      }
        //
        // When the Engine calls:
        //
        //      game->Run();
        //
        // C++ uses runtime polymorphism to execute the implementation
        // corresponding to the actual object.
        //
        // Since game points to a SandBox object, SandBox::Run()
        // executes instead of Application::Run().
        virtual void Run();

    };


    // ========================================================================
    // CLIENT APPLICATION CREATION
    // ========================================================================

    // TO BE DEFINED IN CLIENT!
    //
    // This function is DECLARED by the Engine but DEFINED by the Client.
    //
    // The Engine needs to know that this function exists because
    // RootPoint.h calls it inside main().
    //
    // However, the Engine does NOT know which Application-derived
    // class the Client wants to create.
    //
    // The Client decides that by providing its own implementation.
    //
    // Example implementation inside SandBox.cpp:
    //
    //      class SandBox : public Voxel::Application {
    //          ...
    //      };
    //
    //      Voxel::Application* Voxel::CreateApplication() {
    //          return new SandBox();
    //      }
    //
    // The function returns an Application pointer, but the actual
    // object created is SandBox.
    //
    // This allows the Engine to work with different Client applications
    // without needing to know their concrete class names.
    //
    // The linker connects the Engine's reference to the Client's definition.
    Application* CreateApplication();

}
