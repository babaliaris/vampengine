project "Sandbox"
  targetname "sandbox"
  kind "ConsoleApp"
  VampCommonProjectConfig()

  files {
    "src/**.h", "src/**.c"
  }

  includedirs {
    "%{wks.location}/projects/vampengine/include/"
  }

  links "VampEngine"
