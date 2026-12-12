#include "Voxel.h"
// The compiler and preprocessor will just get a reference for this voxel.h 
// The implementation is given through the voxel.lib that will be given just after adding voxel as a reference in the SandBox Project.

// Dont add VOXEL_BUILD_DLL as a preprocessor in the SandBox Project.
/*
You placed the definition of main() inside a header belonging to the Engine.

But where is that header included?
Inside Voxel.h.
And where is Voxel.h included?
Inside SandBox.cpp.

Therefore:
The definition of main() becomes part of the Sandbox translation unit.
It does not become part of the Engine translation unit merely because the header lives inside the Engine folder.
*/
class SandBox : public Voxel::Application {
	public:
		SandBox() {
			// Constructor implementation
		}
		virtual ~SandBox() {
			// Destructor implementation
		}
		void Run() override {
			std::cout << "SandBox is running!" << std::endl;
		}
};

Voxel::Application* Voxel::CreateApplication() {
	return new SandBox();
}
// FINAL UNDERSTANDING:
// When the SandBox.cpp is in the state to be compiled. In the beginning preprocessor processes the #include and #ifdef then load headers
// files direct into this SandBox.cpp file i.e the translation unit of SandBox.cpp
// So the final code will look like this:
/*
#pragma once
#include <iostream>
#include "Voxel/RootPoint.h"
----------------------------------------- preprocessor loads the Voxel/RootPoint.h file here -----------------------------------------
#pragma once
#include <iostream>

#include "Log.h"
#include "Application.h"
#ifdef VOXEL_PLATFORM_WINDOWS
	extern Voxel::Application* Voxel::CreateApplication();
	int main(int argc, char* argv[]) {
		// Initialize the Voxel Log
		Voxel::Log::Init();
		VX_CORE_INFO("Voxel Engine initialized");
		VX_CLIENT_INFO("Sandbox application initialized");
		//std::cout << Voxel::Log::GetCoreLogger()<< std::endl;

		// Basic Entry Point that is bieng controlled from Voxel Engine's End!
		auto game = Voxel::CreateApplication();
		game->Run();
		delete game;
	}
#else
	#error VOXEL_API Supports Windows for now!
#endif
---------------------------------------- preprocessor loads the Voxel/Log.h file here -----------------------------------------
#pragma once
#include <iostream>

#include <memory>
#include "Core.h"
#include "spdlog/spdlog.h"
namespace Voxel {
	class VOXEL_API Log {
		public:
			static void Init();
			inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return Log::s_CoreLogger; }
			inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return Log::s_ClientLogger; }
		private:
			static std::shared_ptr<spdlog::logger> s_CoreLogger;
			static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};
}
#define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
#define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
#define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)

#define VX_CLIENT_TRACE(...)         ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
#define VX_CLIENT_INFO(...)          ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
#define VX_CLIENT_WARN(...)          ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
#define VX_CLIENT_ERROR(...)         ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
#define VX_CLIENT_CRITICAL(...)      ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)

#include "Application.h"
#ifdef VOXEL_PLATFORM_WINDOWS
	extern Voxel::Application* Voxel::CreateApplication();
	int main(int argc, char* argv[]) {
		// Initialize the Voxel Log
		Voxel::Log::Init();
		VX_CORE_INFO("Voxel Engine initialized");
		VX_CLIENT_INFO("Sandbox application initialized");
		//std::cout << Voxel::Log::GetCoreLogger()<< std::endl;

		// Basic Entry Point that is bieng controlled from Voxel Engine's End!
		auto game = Voxel::CreateApplication();
		game->Run();
		delete game;
	}
#else
	#error VOXEL_API Supports Windows for now!
#endif
----------------------------------------- preprocessor loads the Voxel/Application.h file here -----------------------------------------
#pragma once
#include <iostream>

#include <memory>
#include "Core.h"
#include "spdlog/spdlog.h"
namespace Voxel {
	class VOXEL_API Log {
		public:
			static void Init();
			inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return Log::s_CoreLogger; }
			inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return Log::s_ClientLogger; }
		private:
			static std::shared_ptr<spdlog::logger> s_CoreLogger;
			static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};
}
#define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
#define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
#define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)

#define VX_CLIENT_TRACE(...)         ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
#define VX_CLIENT_INFO(...)          ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
#define VX_CLIENT_WARN(...)          ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
#define VX_CLIENT_ERROR(...)         ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
#define VX_CLIENT_CRITICAL(...)      ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)

#pragma once
#include "Core.h"

namespace Voxel {
	class VOXEL_API Application {
		// Constructor and Destructor
		// Think about when to declare a constructor and destructor as public or private.
		public:
			Application();
			// Virtual... Reason?
			virtual ~Application();
			// Member function to test the application class
			virtual void Run();
	};
	// To be defined in CLIENT!
	Application* CreateApplication();
}

#ifdef VOXEL_PLATFORM_WINDOWS
	extern Voxel::Application* Voxel::CreateApplication();
	int main(int argc, char* argv[]) {
		// Initialize the Voxel Log
		Voxel::Log::Init();
		VX_CORE_INFO("Voxel Engine initialized");
		VX_CLIENT_INFO("Sandbox application initialized");
		//std::cout << Voxel::Log::GetCoreLogger()<< std::endl;

		// Basic Entry Point that is bieng controlled from Voxel Engine's End!
		auto game = Voxel::CreateApplication();
		game->Run();
		delete game;
	}
#else
	#error VOXEL_API Supports Windows for now!
#endif
-------------------------------------------- preprocessor loads the Voxel/Core.h file here But it wont be loaded twice as pragma once doesnt allow it --------------------------------------------
#pragma once
#include <iostream>

#include <memory>
#ifdef VOXEL_PLATFORM_WINDOWS
	#ifdef VOXEL_BUILD_DLL
		#define VOXEL_API __declspec(dllexport)
	#else
		#define VOXEL_API __declspec(dllimport)
	#endif
#else
	#error VOXEL_API Supports Windows for now!
#endif
#include "spdlog/spdlog.h"
namespace Voxel {
	class VOXEL_API Log {
		public:
			static void Init(); // Creates a reference as there isnt a definition and Its job of linker to find the definition in the Voxel.lib file that is linked to the SandBox Project.
			inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return Log::s_CoreLogger; } // Doesnt need a reference
			inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return Log::s_ClientLogger; }
		private:
			static std::shared_ptr<spdlog::logger> s_CoreLogger; // Needs reference as there isnt a definition and Its job of linker to find the definition in the Voxel.lib file that is linked to the SandBox Project.
			static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};
}
#define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
#define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
#define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)

#define VX_CLIENT_TRACE(...)         ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
#define VX_CLIENT_INFO(...)          ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
#define VX_CLIENT_WARN(...)          ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
#define VX_CLIENT_ERROR(...)         ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
#define VX_CLIENT_CRITICAL(...)      ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)

namespace Voxel {
	class VOXEL_API Application {
		// Constructor and Destructor
		// Think about when to declare a constructor and destructor as public or private.
		public:
			Application(); // Need ref
			// Virtual... Reason?
			virtual ~Application(); // NR
			// Member function to test the application class
			virtual void Run(); // NR but will be cancelled as run is overriden in sandbox.cpp
	};
	// To be defined in CLIENT!
	Application* CreateApplication(); // nr
}

#ifdef VOXEL_PLATFORM_WINDOWS
	extern Voxel::Application* Voxel::CreateApplication();
	int main(int argc, char* argv[]) {
		// Initialize the Voxel Log
		Voxel::Log::Init();
		VX_CORE_INFO("Voxel Engine initialized");
		VX_CLIENT_INFO("Sandbox application initialized");
		//std::cout << Voxel::Log::GetCoreLogger()<< std::endl;

		// Basic Entry Point that is bieng controlled from Voxel Engine's End!
		auto game = Voxel::CreateApplication();
		game->Run();
		delete game;
	}
#else
	#error VOXEL_API Supports Windows for now!
#endif
class SandBox : public Voxel::Application {
	public:
		SandBox() {
			// Constructor implementation
		}
		virtual ~SandBox() {
			// Destructor implementation
		}
		void Run() override {
			std::cout << "SandBox is running!" << std::endl;
		}
};

Voxel::Application* Voxel::CreateApplication() {
	return new SandBox();
}
*/
// Now Observe