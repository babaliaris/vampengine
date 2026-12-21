project "VampTest"
  kind "StaticLib"
  VampCommonProjectConfig()

  files {
    "include/vamptest/**.h", "src/**.c"
  }

  includedirs {
    "include/"
  }

