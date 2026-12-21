project "VampEngine"
  kind "SharedLib"
  defines "VAMP_EXPORT_SYMBOLS"
  pic "On"
  VampCommonProjectConfig()

  -- No symbol exports by default.
  visibility "Hidden"
  inlinesvisibility "Hidden"

  files {
    "src/**.c", "include/vampengine/**.h"
  }

  includedirs {
    "include/",
  }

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

  -- Debug mode, for testing the code logic.
  filter "configurations:Debug"
    defines { "VAMP_CONFIG_DEBUG" }

  -- Profiling tools for measuring performance.
  filter "configurations:Profiling"
    defines { "VAMP_CONFIG_PROFILING" }

  -- Production ready code, everything above is stripped away.
  filter "configurations:Release"
    defines { "VAMP_CONFIG_RELEASE" }
  -- ======|All platforms but specific configuration|======= --

