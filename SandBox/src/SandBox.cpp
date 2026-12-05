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

Voxel::Application* Voxel::createApplication() {
	return new SandBox();
}