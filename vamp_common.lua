function VampCommonProjectConfig()
  language "C"
  cdialect "C11"
  warnings "Extra"

  -- ============|Compiler Specific Options|============ --
  filter {} -- Clear all filters

  -- GCC & Clang.
  filter "toolset:gcc or clang"
    fatalwarnings {
      -- Likely bugs
      "return-type", "format", "implicit-fallthrough", "switch",
      "return-local-addr", "uninitialized", "unused-result",

      -- Old C habits that modern C rejects
      "implicit-function-declaration", "implicit-int",
      "int-conversion", "incompatible-pointer-types",
      "strict-prototypes"
    }

  -- Microsoft MSC
  filter "toolset:msc*"
    fatalwarnings {
      -- Likely bugs
      "4715", "4700", "4172", "4062",
      "4477", "4473",          -- printf/scanf: wrong type, too few arguments

      -- Old C habits that modern C rejects
      "4013",                  -- undeclared function
      "4047", "4024", "4133"   -- mismatched pointer/integer types
  }
  -- ============|Compiler Specific Options|============ --


  -- Memory config for GCC & Clang.
  filter { "configurations:Memory", "toolset:gcc or clang" }
    sanitize { "UndefinedBehavior" }
    buildoptions { "-fno-sanitize-recover=undefined" }


  filter {} -- Clear all filters
end
