#pragma once
#include "Log.h"
#include "Application.h"

#ifdef VOXEL_PLATFORM_WINDOWS
//extern lets compiler know that there exists a function named CreateApplication() in the Voxel Engine that is defined in the CLIENT Application.
	extern Voxel::Application* Voxel::CreateApplication();
	// The compiler produces machine code for the call and records the symbol it needs. It doesn't need to know the final address yet.
	// This is an external symbol reference.
	/*
		- A declaration tells the compiler about a function.
		- A definition provides its implementation.
		- The linker connects references to definitions.
	*/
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