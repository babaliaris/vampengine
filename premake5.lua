include "vamp_common.lua"

workspace "VampEngineWorkspace"

  -- Configurations
  defaultplatform "linux_x64"
  platforms {
    "linux_x64", "windows_x64"
  }

  -- Each configuration removes the functionality
  -- of the previous one (in the order below) and
  -- might enable some new funtionalities. Memory
  -- is the only exception that also includes Debug.
  defaultconfiguration "Memory"
  configurations {
    "Memory", "Debug", "Profiling", "Release"
  }

  -- General
  objdir "obj/%{cfg.shortname}/%{prj.name}"
  targetdir "build/%{cfg.shortname}"
  omitframepointer "Off"

  -- =======|Specific Platforms ALL Configurations|======== --
  filter "platforms:linux_x64"
    system "linux"
    architecture "x86_64"

  filter "platforms:windows_x64"
    system "windows"
    architecture "x86_64"

  filter {} -- Clear all filters.
  -- =======|Specific Platforms ALL Configurations|======== --

  -- ======|All platforms but specific configuration|======= --
  filter "configurations:Memory or Debug"
    symbols "On"
    optimize "Off"

  filter "configurations:Profiling"
    symbols "On"
    optimize "On"

  filter "configurations:Release"
    defines { "NDEBUG" }
    symbols "Off"
    optimize "On"

  filter "configurations:Memory"
    sanitize { "Address" }

  filter {} -- Clear all filters.
  -- ======|All platforms but specific configuration|======= --

  -- Memory Config for MSC.
  filter { "configurations:Memory", "toolset:msc*" }
    incrementallink "Off"
    editandcontinue "Off"
  filter {} -- Clear all filters.

  include "projects/vamptest/vamptest.lua"
  include "projects/vampengine/vampengine.lua"
  include "projects/sandbox/sandbox.lua"
  include "projects/unittests/unittests.lua"

