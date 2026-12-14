
#pragma once

// Provides std::shared_ptr, a smart pointer that manages the lifetime
// of dynamically allocated objects through reference counting.
//
// We use it to manage our spdlog logger objects without manually
// managing their memory using new and delete.
#include <memory>

#include "Core.h"
#include "spdlog/spdlog.h"


namespace Voxel {

    class VOXEL_API Log {

    public:

        // Declaration of Init().
        //
        // Its implementation is provided separately in Log.cpp.
        // The linker will resolve this external function reference
        // using the compiled Voxel Engine library.
        static void Init();


        // STATIC REASON?
        //
        // A static member function belongs to the CLASS itself,
        // rather than to an individual object of that class.
        //
        // Therefore, we can call it without creating a Log object:
        //
        // Voxel::Log::GetCoreLogger();
        //
        // INLINE REASON?
        //
        // These functions are defined directly inside the class.
        // Functions defined inside a class definition are implicitly inline.
        //
        // This allows their definitions to be available wherever
        // Log.h is included.
        //
        // C++17 NOTE:
        // Inline variables allow static data members to be defined
        // and initialized directly inside a class definition.
        // However, we are NOT using inline static variables here.
        // Our static logger variables are defined separately in Log.cpp.


        // Returns a reference to the shared_ptr holding the Core Logger.
        //
        // IMPORTANT:
        // We return a reference (&), not a copy of the shared_ptr.
        // This avoids unnecessarily copying the smart pointer.
        //
        // The actual logger object is managed through shared_ptr.
        inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() {
            return Log::s_CoreLogger;
        }


        // Returns a reference to the shared_ptr holding the Client Logger.
        inline static std::shared_ptr<spdlog::logger>& GetClientLogger() {
            return Log::s_ClientLogger;
        }


    private:

        // STATIC REASON?
        //
        // Static data members belong to the class itself,
        // not to individual Log objects.
        //
        // Therefore, there will be one Core Logger shared across
        // all parts of the Engine that access this member.
        //
        // Similarly, there will be one Client Logger.
        //
        // IMPORTANT:
        // static does NOT automatically mean that the variable
        // is initialized only once.
        //
        // It means there is one class-level member rather than
        // a separate copy inside every Log object.
        //
        // These variables are DECLARED here.
        // Their actual DEFINITIONS are provided separately in Log.cpp.
        //
        // The linker resolves references to these definitions.


        // Core Engine Logger.
        static std::shared_ptr<spdlog::logger> s_CoreLogger;

        // Client Application Logger.
        static std::shared_ptr<spdlog::logger> s_ClientLogger;

    };

}


// ============================================================================
// WHY ::Voxel INSTEAD OF JUST Voxel?
// ============================================================================

/*

    ::Voxel means the Voxel namespace located in the GLOBAL namespace.

    The :: operator at the beginning tells the compiler to start
    name lookup from the global namespace.

    Let's understand why this matters.

    Imagine our logging macro is used inside another namespace called Game.

        namespace Game
        {
            namespace Voxel
            {
                // Some other Voxel namespace.
            }

            void Start()
            {
                Voxel::Log::GetCoreLogger()->info("Hello");
            }
        }

    Here, Voxel::Log may resolve to Game::Voxel::Log because
    name lookup can find the nested Voxel namespace first.

    But:

        ::Voxel::Log::GetCoreLogger()->info("Hello");

    Explicitly tells the compiler to start looking from the global namespace
    and use the actual Voxel Engine namespace.

    IMPORTANT:

    ::Voxel  = Global namespace's Voxel namespace.

    Voxel    = A name that is resolved through normal name lookup.

    This is called QUALIFIED NAME LOOKUP.

*/


// ============================================================================
// CORE ENGINE LOGGING MACROS
// ============================================================================

// These macros are intended for logging messages from the Voxel Engine.
//
// __VA_ARGS__ represents the arguments passed to the macro.
//
// For example:
//
// VX_CORE_INFO("Engine initialized");
//
// Expands approximately into:
//
// ::Voxel::Log::GetCoreLogger()->info("Engine initialized");
//
// The preprocessor performs this macro substitution before compilation.
//
// TRACE    = Very detailed diagnostic information.
// INFO     = General informational messages.
// WARN     = Something unexpected happened, but execution can continue.
// ERROR    = An operation failed.
// CRITICAL = A serious failure.


#define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
#define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
#define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)


// ============================================================================
// CLIENT APPLICATION LOGGING MACROS
// ============================================================================

// These macros are intended for logging messages from the Client Application.
//
// The Client Logger is separate from the Core Logger.
//
// This separation helps distinguish messages generated by the Engine
// from messages generated by the application using the Engine.


#define VX_CLIENT_TRACE(...)         ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
#define VX_CLIENT_INFO(...)          ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
#define VX_CLIENT_WARN(...)          ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
#define VX_CLIENT_ERROR(...)         ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
#define VX_CLIENT_CRITICAL(...)      ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)
