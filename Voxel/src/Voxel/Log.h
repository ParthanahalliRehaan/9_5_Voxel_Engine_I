#pragma once

#include <memory>
#include "Core.h"
#include "spdlog/spdlog.h"

namespace Voxel {
	class VOXEL_API Log {
		public:
			static void Init();
			// With C++17 inline variables, we can define and initialize it directly in the header, Less boilerPlate Code
			// Static Reason? To be able to call the Function without a instance of the Class.
			inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return Log::s_CoreLogger; }
			inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return Log::s_ClientLogger; }
		private:
			// Static Reason? To make sure the logger variable is initialized once.
			static std::shared_ptr<spdlog::logger> s_CoreLogger;
			static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};
}

//	::Voxel Reason ? 
//	Now imagine our logging macro is used inside Game 
//		namespace Game
//		{
//			void Start()
//			{
//				Voxel::Log::CoreLogger->info("Hello");
//			}
//		}
//	The compiler may resolve Voxel as Game::Voxel, rather than the actual engine namespace ::Voxel.
//	But
//		::Voxel::Log::CoreLogger->info("Hello");
//	Explicitly tells the compiler to use the global Voxel namespace.

// Core Engine Logging Macros
#define VX_CORE_TRACE(...)    ::Voxel::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define VX_CORE_INFO(...)     ::Voxel::Log::GetCoreLogger()->info(__VA_ARGS__)
#define VX_CORE_WARN(...)     ::Voxel::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define VX_CORE_ERROR(...)    ::Voxel::Log::GetCoreLogger()->error(__VA_ARGS__)
#define VX_CORE_CRITICAL(...) ::Voxel::Log::GetCoreLogger()->critical(__VA_ARGS__)

// Client Application Logging Macros
#define VX_CLIENT_TRACE(...)         ::Voxel::Log::GetClientLogger()->trace(__VA_ARGS__)
#define VX_CLIENT_INFO(...)          ::Voxel::Log::GetClientLogger()->info(__VA_ARGS__)
#define VX_CLIENT_WARN(...)          ::Voxel::Log::GetClientLogger()->warn(__VA_ARGS__)
#define VX_CLIENT_ERROR(...)         ::Voxel::Log::GetClientLogger()->error(__VA_ARGS__)
#define VX_CLIENT_CRITICAL(...)      ::Voxel::Log::GetClientLogger()->critical(__VA_ARGS__)