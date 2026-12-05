workspace "Voxel"
	architecture "x64"
	configurations {
		"Debug",
		"Release",
		"Dist"
	}
-- Debug Vs Release Vs Dist(Distribution) Configurations
--[[
+----------------+-----------------------+---------------------+-------------------------+
| Feature        | Debug                 | Release             | Dist (Distribution)     |
+----------------+-----------------------+---------------------+-------------------------+
| Purpose        | Find bugs             | Test performance    | Ship to players         |
| Optimisation   | Off                   | On                  | Maximum                 |
| Debug Symbols  | Full                  | Limited             | None                    |
| Assertions     | Enabled               | Usually Disabled    | Disabled                |
| Logging        | Full                  | Reduced             | Minimal/Removed         |
| Performance    | Slow                  | Fast                | Fastest                 |
| Build Size     | Largest               | Smaller             | Smallest                |
| Debugging      | Easy                  | Harder              | Very Hard               |
| Used By        | Developers            | QA/Testers          | End Users               |
+----------------+-----------------------+---------------------+-------------------------+
Remember:
Debug   = Find Bugs
Release = Test Performance
Dist    = Distribute/Ship Game
]]

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"
project "Voxel"
	location "Voxel"
	kind "SharedLib"
	language "C++"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

	files {
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp"
	}

	includedirs {
				"%{prj.name}/vendor/spdlog/include"
	}
	-- staticruntime is used for linking the runtime libraries in a  static manner. This is important for shared libraries to avoid runtime issues.
	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"
		defines {
			"VOXEL_PLATFORM_WINDOWS",
			"VOXEL_BUILD_DLL"
		}

	-- Wont work Reason:
	-- postbuildcommands {
	--     ("{COPY} %{cfg.buildtarget.relpath} ../bin/" .. outputdir .. "/SandBox")
	-- }

	--[[
		REASON:
		{COPY} is a Premake token intended to be expanded by Premake.
		However, in the generated Visual Studio build event, it is
		being passed literally to Windows CMD.

		Windows CMD does not recognize {COPY} as a command.

		FIX:
		Use Windows' native copy command instead.

		postbuildcommands {
			'copy /Y "%{wks.location}bin\\' .. outputdir .. '\\Voxel\\Voxel.dll" "%{wks.location}bin\\' .. outputdir .. '\\SandBox\\Voxel.dll"'
		}

		/Y:
		Automatically overwrites the destination file without prompting.

		%{wks.location}:
		Expands to the workspace directory.

		outputdir:
		Selects the appropriate build configuration directory.

		%{cfg.targetdir}:
		Expands to the current project's output directory.

		Then regenerate your Visual Studio project files using Premake.
	]]

	--[[
		%{cfg.buildtarget.relpath}

		DEFINITION:
		Premake token that expands to the relative path of the
		generated build target (EXE/DLL/LIB).

		Example Expansion:
		bin/Debug/MyApp.exe

		RELATIVE PATH:
		A path resolved relative to the current working directory.

		Example:
		bin/Debug/MyApp.exe

		ABSOLUTE PATH:
		A complete path starting from the drive root.

		Example:
		C:/Projects/MyApp/bin/Debug/MyApp.exe

		IMPORTANT:
		Relative paths depend on the working directory of the process
		executing the command. Absolute paths avoid that ambiguity.
	]]

	-- To check whether a macro is used somewhere in entire solution.
	-- Control F -> Find in Entire Solution.
		
	filter "Configurations:Debug" 
		defines "VOXEL_DEBUG"
		symbols "On"
	filter "Configurations:Release" 
		defines "VOXEL_RELEASE"
		symbols "Off"
	filter "Configurations:Dist" 
		defines "VOXEL_DIST"
		symbols "Off"
	--[[
	filter { "system:windows", "Configurations:Debug" }
	buildoptions "/MT"

	Explanation:
	filter { "system:windows", "Configurations:Debug" }
	- Applies the following settings only when:
	  - Target OS is Windows
	  - Build configuration is Debug

	buildoptions "/MT"
	- Passes the /MT compiler flag to MSVC (Microsoft Visual C++).

	What does /MT do?
	- Links the C Runtime (CRT) library statically into the executable.
	- The runtime code becomes part of your .exe/.dll.
	- No dependency on the Visual C++ Runtime DLLs for that runtime.

	Common Runtime Options:
	- /MT   = Multi-threaded Static Runtime (Release)
	- /MTd  = Multi-threaded Static Runtime (Debug)
	- /MD   = Multi-threaded DLL Runtime (Release)
	- /MDd  = Multi-threaded DLL Runtime (Debug)

	Example:
	filter { "system:windows", "Configurations:Debug" }
		buildoptions "/MT"

	Meaning:
	"When building a Windows Debug configuration, compile using the static C runtime library."

	Benefits:
	- Easier deployment.
	- Fewer runtime DLL dependencies.
	- Application is more self-contained.

	Drawbacks:
	- Larger executable size.
	- Multiple modules may have separate copies of the CRT.
	- Usually /MD is preferred for larger projects.
	]]
	filter { "system:windows", "Configurations:Debug" }
		buildoptions { "/MT", "/utf-8" }

project "SandBox"
	location "SandBox"
	kind "ConsoleApp"
	language "C++"
	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin-int/" .. outputdir .. "/%{prj.name}")
	files {
		"%{prj.name}/src/**.h",
		"%{prj.name}/src/**.cpp"
	}
	includedirs {
		"Voxel/vendor/spdlog/include",
		"Voxel/src"
	}
	links {
		"Voxel"
	}
	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"
		defines {
			"VOXEL_PLATFORM_WINDOWS"
		}
	filter "Configurations:Debug" 
		defines "VOXEL_DEBUG"
		symbols "On"
	filter "Configurations:Release" 
		defines "VOXEL_RELEASE"
		symbols "Off"
	filter "Configurations:Dist" 
		defines "VOXEL_DIST"
		symbols "Off"
	filter { "system:windows", "Configurations:Debug" }
		buildoptions { "/MT", "/utf-8" }
	postbuildcommands {
		'copy /Y "%{wks.location}bin\\' .. outputdir .. '\\Voxel\\Voxel.dll" "%{wks.location}bin\\' .. outputdir .. '\\SandBox\\Voxel.dll"'
	}
