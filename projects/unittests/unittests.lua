project "Unittests"
  targetname "unittests"
  kind "ConsoleApp"
  VampCommonProjectConfig()

  files {
    "src/**.h", "src/**.c"
  }

  includedirs {
    "%{wks.location}/projects/vamptest/include/",
    "%{wks.location}/projects/vampengine/include/"
  }

  links {
    "VampTest",
    "VampEngine"
  }

