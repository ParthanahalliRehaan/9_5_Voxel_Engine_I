#pragma once

#ifdef VOXEL_PLATFORM_WINDOWS
	extern Voxel::Application* Voxel::createApplication();
#else
	#error VOXEL_API Supports Windows for now!
#endif

int main() {
	// Basic Entry Point that is bieng controlled from Voxel Engine's End!
	auto game = Voxel::createApplication();
	game->Run();
	delete game;
}