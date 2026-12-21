project "Sandbox"
  targetname "sandbox"
  language "C"
  cdialect "C11"
  kind "ConsoleApp"
  warnings "Extra"
  symbols "On"
  optimize "Off"

  files {
    "src/**.h", "src/**.c"
  }

  includedirs {
    "%{wks.location}/projects/vampengine/include/"
  }

  links "VampEngine"
