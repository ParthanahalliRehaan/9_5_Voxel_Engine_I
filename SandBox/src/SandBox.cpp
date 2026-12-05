#include "Voxel.h"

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

// After the Logging Video https://www.youtube.com/watch?v=dZr-53LAlOw&list=PLlrATfBNZ98dC-V-N3m0Go4deliWHPFwT&index=6
// I learnt that the VOXEL_BUILD_DLL must'nt be defined as a preprocessor in the SandBox Project. 
// As Both projects will see VOXEL_BUILD_DLL as export not import. So It causes unlinked errors.
// Reason: The Application will export the log class hence not importing the loggers that are s_ClientLogger and s_CoreLogger.