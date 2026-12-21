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

  include "projects/vampengine/vampengine.lua"
  include "projects/sandbox/sandbox.lua"
  include "projects/vamptest/vamptest.lua"

