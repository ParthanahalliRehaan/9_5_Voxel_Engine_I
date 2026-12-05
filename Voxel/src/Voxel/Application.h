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

