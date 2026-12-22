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

