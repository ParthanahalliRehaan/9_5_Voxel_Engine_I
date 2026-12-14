
workspace "Voxel"
	architecture "x64"
	configurations {
		"Debug",
		"Release",
		"Dist"
	}

-- DEBUG vs RELEASE vs DIST (DISTRIBUTION) CONFIGURATIONS
--[[
+----------------+-----------------------+---------------------+-------------------------+
| Feature        | Debug                 | Release             | Dist (Distribution)     |
+----------------+-----------------------+---------------------+-------------------------+
| Purpose        | Find bugs             | Test performance    | Ship to players         |
| Optimisation   | Off (usually)         | On                  | On (often aggressive)   |
| Debug Symbols  | Full                  | Limited/Optional    | Usually None            |
| Assertions     | Enabled               | Usually Disabled    | Disabled                |
| Logging        | Full                  | Reduced             | Minimal/Removed         |
| Performance    | Usually Slower        | Fast                | Fast                    |
| Build Size     | Usually Largest       | Smaller             | Smaller                 |
| Debugging      | Easy                  | Harder              | Very Hard               |
| Used By        | Developers            | QA/Testers          | End Users               |
+----------------+-----------------------+---------------------+-------------------------+

Remember:

Debug   = Find Bugs
Release = Test Performance
Dist    = Distribute/Ship Game

IMPORTANT:
These are common conventions, not rules enforced by C++ or Premake.

The actual optimization level, symbols, assertions and logging
depend on the settings you configure for each build.
]]

-- This variable creates a directory name based on the current build configuration.
-- Example:
-- Debug-Windows-x64
-- Release-Windows-x64
-- Dist-Windows-x64
--
-- %{cfg.buildcfg}    = Current configuration (Debug/Release/Dist)
-- %{cfg.system}      = Target operating system (Windows)
-- %{cfg.architecture}= Target architecture (x64)
--
-- outputdir is reused below so different configurations do not overwrite
-- one another's build outputs.
outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"


project "Voxel"
	location "Voxel"
	kind "SharedLib"
	language "C++"

	-- targetdir:
	-- Directory where the final build target is placed.
	-- Since this project is a SharedLib, the main output is Voxel.dll.
	--
	-- Example:
	-- bin/Debug-Windows-x64/Voxel/Voxel.dll
	targetdir ("bin/" .. outputdir .. "/%{prj.name}")

	-- objdir:
	-- Directory where intermediate object files are placed.
	-- Source files are compiled into .obj files before linking.
	--
	-- Example:
	-- bin-int/Debug-Windows-x64/Voxel/
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	-- files:
	-- Tells Premake which source files belong to this project.
	--
	-- %{prj.name} = Current project name, which is "Voxel".
	-- ** means search recursively through subdirectories.
	-- *.h and *.cpp select header and C++ source files.
	files {
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp"
	}

	-- includedirs:
	-- Adds directories that the compiler should search when resolving
	-- #include directives.
	--
	-- This allows us to write:
	-- #include <spdlog/spdlog.h>
	--
	-- instead of specifying the full filesystem path.
	includedirs {
		"%{prj.name}/vendor/spdlog/include"
	}

	-- filter:
	-- Premake filters let us apply settings only to projects/configurations
	-- that match certain conditions.
	--
	-- Everything below this filter applies to Windows until another
	-- filter replaces it or the filters are cleared.
	filter "system:windows"

		-- Use the C++17 language standard.
		cppdialect "C++17"

		-- Tell Premake to use the static version of the C/C++ runtime library.
		--
		-- This is a Premake setting, not simply a compiler optimization.
		-- On MSVC, staticruntime "On" selects /MT for Release and /MTd
		-- for Debug, unless overridden by other build settings.
		--
		-- Both the Engine DLL and Sandbox EXE should use compatible
		-- runtime settings.
		staticruntime "On"

		-- Use the latest Windows SDK available to Visual Studio.
		systemversion "latest"

		-- Defines preprocessor macros for this Windows project.
		--
		-- These are equivalent to:
		-- #define VOXEL_PLATFORM_WINDOWS
		-- #define VOXEL_BUILD_DLL
		--
		-- VOXEL_PLATFORM_WINDOWS:
		-- Lets the code identify that the target platform is Windows.
		--
		-- VOXEL_BUILD_DLL:
		-- Tells Core.h that we are currently BUILDING the Voxel DLL.
		-- Therefore VOXEL_API should expand to __declspec(dllexport).
		defines {
			"VOXEL_PLATFORM_WINDOWS",
			"VOXEL_BUILD_DLL"
		}

	-- WON'T WORK REASON:
	--[[
	-- postbuildcommands {
	--     ("{COPY} %{cfg.buildtarget.relpath} ../bin/" .. outputdir .. "/SandBox")
	-- }

	{COPY} is a Premake token intended to be expanded by Premake
	into an appropriate copy command for the target platform.

	If the generated build event passes {COPY} literally to Windows CMD,
	CMD will not recognize it as a command.

	The problem is not that {COPY} is inherently invalid.
	The generated command must be checked to see whether Premake
	expanded the token correctly.

	FIX USED BELOW:
	Use Windows' native copy command directly.

	postbuildcommands {
		'copy /Y "%{wks.location}bin\\' .. outputdir .. '\\Voxel\\Voxel.dll" "%{wks.location}bin\\' .. outputdir .. '\\SandBox\\Voxel.dll"'
	}

	/Y:
	Automatically overwrites the destination file without prompting.

	%{wks.location}:
	Expands to the workspace location.

	outputdir:
	Selects the appropriate build configuration directory.

	IMPORTANT:
	After changing a Premake script, regenerate the Visual Studio
	project files so the generated build events are updated.
	]]

	--[[
		%{cfg.buildtarget.relpath}

		DEFINITION:
		Premake token that expands to the relative path of the
		generated build target (EXE/DLL/LIB).

		Example Expansion:
		bin/Debug-Windows-x64/Voxel/Voxel.dll

		RELATIVE PATH:
		A path resolved relative to the working directory of the
		process executing the command.

		Example:
		bin/Debug-Windows-x64/Voxel/Voxel.dll

		ABSOLUTE PATH:
		A complete path starting from the drive root.

		Example:
		C:/Projects/MyApp/bin/Debug-Windows-x64/Voxel/Voxel.dll

		IMPORTANT:
		Relative paths depend on the working directory of the process
		executing the command.

		Absolute paths avoid that particular ambiguity.

		NOTE:
		%{cfg.buildtarget.relpath} is a Premake token.
		It is not a C++ variable or a Windows environment variable.
	]]

	-- To check whether a macro is used somewhere in the entire solution:
	-- Visual Studio -> Ctrl + Shift + F -> Find in Entire Solution.
	--
	-- Example:
	-- Search for VOXEL_DEBUG to find every place where this macro is used.

	filter "Configurations:Debug"

		-- Defines:
		-- #define VOXEL_DEBUG
		--
		-- We can use this macro in C++ code with:
		--
		-- #ifdef VOXEL_DEBUG
		--     // Debug-only code
		-- #endif
		defines "VOXEL_DEBUG"

		-- Enables debug information for the compiler/linker.
		-- This makes debugging easier because the debugger can associate
		-- machine instructions with source code and variable information.
		symbols "On"

	filter "Configurations:Release"

		-- Defines:
		-- #define VOXEL_RELEASE
		defines "VOXEL_RELEASE"

		-- Disables debug symbols for this configuration.
		-- This does not automatically enable optimization.
		-- Optimization must be configured separately.
		symbols "Off"

	filter "Configurations:Dist"

		-- Defines:
		-- #define VOXEL_DIST
		defines "VOXEL_DIST"

		-- Disables debug symbols for this configuration.
		-- Distribution builds commonly use optimization and remove
		-- development-only features, but those settings must be configured.
		symbols "Off"


	--[[
	filter { "system:windows", "Configurations:Debug" }
	buildoptions "/MT"

	EXPLANATION:

	filter { "system:windows", "Configurations:Debug" }

	Applies the following settings only when BOTH conditions match:

	- Target operating system is Windows.
	- Build configuration is Debug.

	buildoptions "/MT"

	Passes an additional compiler option to MSVC.

	IMPORTANT:
	/MT is a compiler option that selects the static Release CRT.
	For Debug, the corresponding option is /MTd.

	However, when using Premake's:
	staticruntime "On"

	Premake normally selects the appropriate runtime automatically:
	- Debug   -> /MTd
	- Release -> /MT

	So manually adding /MT to Debug is incorrect because it conflicts
	with the Debug runtime selection.

	COMMON MSVC RUNTIME OPTIONS:

	/MT   = Multi-threaded Static Runtime (Release)
	/MTd  = Multi-threaded Static Runtime (Debug)
	/MD   = Multi-threaded DLL Runtime (Release)
	/MDd  = Multi-threaded DLL Runtime (Debug)

	STATIC RUNTIME:
	- Runtime library code is linked statically into the module.
	- Reduces dependency on the Visual C++ runtime DLLs.
	- Can increase executable/DLL size.
	- Different modules can contain separate CRT instances.

	DYNAMIC RUNTIME:
	- Uses the Visual C++ runtime DLLs.
	- Modules can share the runtime through those DLLs.
	- Requires compatible runtime deployment.

	IMPORTANT FOR ENGINE DLLs:
	When passing C++ objects, memory ownership, or CRT-managed resources
	across a DLL boundary, the modules should use compatible runtime
	configurations and carefully manage allocation/deallocation.

	For this project, staticruntime "On" already handles the
	configuration-specific /MT and /MTd choice.
	]]

	-- This filter applies only to Windows Debug builds.
	filter { "system:windows", "Configurations:Debug" }

		-- /MT is intentionally NOT added here.
		-- staticruntime "On" already selects /MTd for Debug.
		--
		-- /utf-8 tells MSVC to interpret source and execution character
		-- sets as UTF-8, helping prevent problems with non-ASCII text
		-- in source files and string literals.
		buildoptions { "/utf-8" }


project "SandBox"
	location "SandBox"
	kind "ConsoleApp"
	language "C++"

	-- Final executable output directory.
	-- Example:
	-- bin/Debug-Windows-x64/SandBox/SandBox.exe
	targetdir ("bin/" .. outputdir .. "/%{prj.name}")

	-- Intermediate .obj files for this project.
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	-- Include all Sandbox header and source files.
	files {
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp"
	}

	-- Directories searched by the compiler for #include directives.
	includedirs {
		"Voxel/vendor/spdlog/include",
		"Voxel/src"
	}

	-- links:
	-- Tells the linker that the Sandbox executable depends on Voxel.
	--
	-- This allows Sandbox to use the Engine's exported functions/classes.
	--
	-- Because Voxel is a SharedLib, the linker uses the import library
	-- generated for Voxel.dll (typically Voxel.lib).
	--
	-- At runtime, Windows must also be able to locate Voxel.dll.
	links {
		"Voxel"
	}

	filter "system:windows"

		-- Use C++17.
		cppdialect "C++17"

		-- Use the static C/C++ runtime.
		-- Premake selects /MTd for Debug and /MT for Release.
		staticruntime "On"

		-- Use the latest Windows SDK available.
		systemversion "latest"

		-- Defines Windows platform support.
		--
		-- NOTICE:
		-- We do NOT define VOXEL_BUILD_DLL here.
		-- Sandbox is consuming the Engine DLL, not building it.
		--
		-- Therefore VOXEL_API should expand to __declspec(dllimport)
		-- when compiling Sandbox.
		defines {
			"VOXEL_PLATFORM_WINDOWS"
		}

	filter "Configurations:Debug"

		-- #define VOXEL_DEBUG
		defines "VOXEL_DEBUG"

		-- Generate debug symbols.
		symbols "On"

	filter "Configurations:Release"

		-- #define VOXEL_RELEASE
		defines "VOXEL_RELEASE"

		-- Disable debug symbols.
		symbols "Off"

	filter "Configurations:Dist"

		-- #define VOXEL_DIST
		defines "VOXEL_DIST"

		-- Disable debug symbols.
		symbols "Off"

	filter { "system:windows", "Configurations:Debug" }

		-- /utf-8:
		-- Use UTF-8 for source and execution character sets.
		--
		-- Do not add /MT manually here either.
		-- staticruntime "On" already selects /MTd for Debug.
		buildoptions { "/utf-8" }

	-- POST-BUILD COMMAND:
	-- Runs after the Sandbox project has been built successfully.
	--
	-- The Voxel project produces Voxel.dll.
	-- The Sandbox executable needs that DLL at runtime.
	--
	-- This command copies Voxel.dll into the Sandbox output directory
	-- so Windows can find it when Sandbox.exe starts.
	--
	-- Source:
	-- bin/<configuration>/Voxel/Voxel.dll
	--
	-- Destination:
	-- bin/<configuration>/SandBox/Voxel.dll
	--
	-- /Y overwrites the destination without asking for confirmation.
	--
	-- %{wks.location} expands to the workspace location.
	-- outputdir contains the current configuration/platform/architecture.
	postbuildcommands {
		'copy /Y "%{wks.location}bin\\' .. outputdir .. '\\Voxel\\Voxel.dll" "%{wks.location}bin\\' .. outputdir .. '\\SandBox\\Voxel.dll"'
	}
