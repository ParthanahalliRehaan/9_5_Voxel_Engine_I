#pragma once
// Please define the preprocessor macro VOXEL_PLATFORM_WINDOWS And VOXEL_BUILD_DLL in the project properties under C/C++ -> Preprocessor -> Preprocessor Definitions. 
// This will ensure that the code is only compiled on Windows platforms.
#ifdef VOXEL_PLATFORM_WINDOWS
	#ifdef VOXEL_BUILD_DLL
		#define VOXEL_API __declspec(dllexport)
	#else
		#define VOXEL_API __declspec(dllimport)
	#endif
#else
	#error VOXEL_API Supports Windows for now!
#endif