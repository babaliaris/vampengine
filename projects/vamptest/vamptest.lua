project "Vamptest"
  targetname "vamptest"
  kind "ConsoleApp"
  VampCommonProjectConfig()

  files {
    "src/**.h", "src/**.c"
  }

  includedirs {
    "%{wks.location}/projects/vampengine/include/"
  }

  links "VampEngine"
