project "VampEngine"
  language "C"
  cdialect "C11"
  kind "SharedLib"
  defines "VAMP_EXPORT_SYMBOLS"
  omitframepointer "Off"
  warnings "Extra"
  symbols "On"
  optimize "Off"
  pic "On"

  -- No symbol exports by default.
  visibility "Hidden"
  inlinesvisibility "Hidden"

  files {
    "src/**.c", "include/vampengine/**.h"
  }

  includedirs {
    "include/",
  }

  -- ============|Compiler Specific Options|============ --
  filter {}
  filter "toolset:gcc or clang"
    fatalwarnings {
      "return-type", "format", "implicit-fallthrough", "switch",
      "delete-non-virtual-dtor", "return-local-addr", "uninitialized",
      "unused-result"
    }

  filter "toolset:msc*"
    fatalwarnings {
      "4715", "4700", "4172", "4834", "4062", "4265", "5205",
      "4062", "4265"
    }
  -- ============|Compiler Specific Options|============ --

  -- ======|All configurations but specific platforms|====== --
  filter {} -- clear all fitlers.

  filter "platforms:linux_x64"
    defines { "VAMP_PLATFORM_LINUX_X64" }

  filter "platforms:windows_x64"
    defines { "VAMP_PLATFORM_WINDOWS_X64" }
  -- ======|All configurations but specific platforms|====== --


  -- ======|All platforms but specific configuration|======= --
  filter {} -- clear all fitlers.

  -- Full debug mode, including memory tools & sanitization
  filter "configurations:Memory"
    defines { "VAMP_CONFIG_MEMORY", "VAMP_CONFIG_DEBUG" }
    sanitize {"Address", "UndefinedBehavior"}

  -- Debug mode, for testing the code logic.
  filter "configurations:Debug"
    defines { "VAMP_CONFIG_DEBUG" }

  -- Profiling tools for measuring performance.
  filter "configurations:Profiling"
    defines { "VAMP_CONFIG_PROFILING" }
    optimize "On"

  -- Production ready code, everything above is stripped away.
  filter "configurations:Release"
    defines { "VAMP_CONFIG_RELEASE" }
    symbols "Off"
    optimize "On"
  -- ======|All platforms but specific configuration|======= --

