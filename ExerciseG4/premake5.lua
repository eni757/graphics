workspace "COMP3812-OpenGL"
	language "C++"
	cppdialect "C++23"

	platforms { "x64" }
	configurations { "debug", "release" }


	startproject "exG4"

	enablepch "Off"
	multiprocessorcompile "On"
	visibility "Hidden"
	vectorextensions "AVX2"

	debugdir "%{wks.location}"
	objdir "_build_/%{cfg.buildcfg}-%{cfg.platform}-%{cfg.toolset}"
	targetsuffix "-%{cfg.buildcfg}-%{cfg.platform}-%{cfg.toolset}"
	
	-- Default toolset options
	filter "toolset:gcc or toolset:clang"
		linkoptions { "-pthread" }
		buildoptions { "-march=native", "-Wall", "-pthread" }

		-- Variable-length arrays (VLAs) are an extension that GCC and clang
		-- have long supported. However, they are not part of the C++ standard.
		-- (MSVC will not compile code with VLAs.)
		buildoptions { "-Werror=vla" }

	filter "toolset:gcc" 
		links { "stdc++exp" }

	filter "toolset:msc-*"
		warnings "extra" -- this enables /W4; default is /W3
		--buildoptions { "/W4" }
		buildoptions { "/utf-8" }
		buildoptions { "/permissive-" }
		defines { "_CRT_SECURE_NO_WARNINGS=1" }
		defines { "_SCL_SECURE_NO_WARNINGS=1" }

		buildoptions {
			"/wd4456", -- declaration of 'foo' hides previous local declaration
		}

	filter "*"

	-- default libraries
	filter "system:linux"
		links "dl"
	
	filter "system:windows"
		links { "OpenGL32", "gdi32", "Shlwapi" }

	filter "*"

	-- default outputs
	filter "kind:StaticLib"
		targetdir "lib/"

	filter "kind:ConsoleApp"
		targetdir "bin/"
		targetextension ".exe"
	
	filter "*"

	--configurations
	filter "debug"
		symbols "On"
		defines { "_DEBUG=1" }

	filter "release"
		optimize "On"
		defines { "NDEBUG=1" }

	filter "*"

-- Third party dependencies
include "third_party" 

-- Projects
project "exG4"
	local sources = { 
		"exG4/**.cpp",
		"exG4/**.hpp",
		"exG4/**.hxx",
		"exG4/**.inl"
	}

	kind "ConsoleApp"
	location "exG4"

	files( sources )

	dependson "exG4-shaders"

	uses "vmlib"
	uses "support"

	uses "x-glad"
	uses "x-glfw"
	uses "x-rapidobj"

project "exG4-shaders"
	local shaders = { 
		"assets/ex4/*.vert",
		"assets/ex4/*.frag",
		"assets/ex4/*.geom",
		"assets/ex4/*.tesc",
		"assets/ex4/*.tese",
		"assets/ex4/*.comp"
	}

	kind "Utility"
	location "assets/ex4"

	files( shaders )

project "support"
	kind "StaticLib"

	location "."
	files {
		"support/**.hpp",
		"support/**.cpp"
	}

	uses "x-glad"
	uses "x-glfw"

	usage "PUBLIC"
		includedirs "support/include"

	usage "INTERFACE"
		links "support"

project "vmlib"
	kind "StaticLib"

	location "."
	files {
		"vmlib/**.cpp",
		"vmlib/**.hpp"
	}

	usage "PUBLIC"
		includedirs "vmlib/include"

	usage "INTERFACE"
		links "vmlib"


--EOF
