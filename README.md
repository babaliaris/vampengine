# VampEngine

VampEngine is an engine written in C11 and built as a shared
library, for Linux x64 and Windows x64. Its public API is
designed to be hard to misuse:

- **Vulkan-inspired configuration structs.** Every public
  config struct carries its type and version, set by an `Init`
  function compiled into your application. The engine checks
  both before using the struct, so a wrong struct, an
  uninitialized one or one from an incompatible header is
  rejected with a status code instead of being read as garbage.
- **Every call reports how it went.** Public functions return
  either nothing or an `int32_t` status code (`VAMP_STATUS_*`:
  0 for success, negative for errors), and results
  are written through output parameters. Each possible status
  is documented, and calling a function too early (for example
  before its module is initialized) is reported, not ignored.
- **Mistakes caught at compile time.** Printf-style functions
  have their format strings checked by the compiler, ignoring
  an important result produces a warning, and the engine builds
  with strict warnings, many of them fatal.
- **Undefined behaviour hunted down in development builds.**
  The default build configuration runs with AddressSanitizer and
  UndefinedBehaviorSanitizer, and stops at the first error.
- **Only the public API is exported.** Engine symbols are hidden
  by default, so internals can change without breaking your
  application.

> **Status:** early work in progress. The build system, the API
> conventions, a logger and a unit testing framework exist; the
> engine itself does not yet.

## Table of contents

- [Dependencies](#dependencies)
- [Building](#building)
  - [Build configurations](#build-configurations)
- [Running](#running)
  - [Unit tests](#unit-tests)
- [Repository architecture](#repository-architecture)
  - [Projects](#projects)
  - [Directory layout](#directory-layout)
  - [Engine modules](#engine-modules)
- [Credits](#credits)
- [License](#license)

## Dependencies

Building currently works on **Linux x86_64**. Windows x64 is a
target platform, but there is no build script for it yet.

| Dependency | Needed for | Notes |
| --- | --- | --- |
| GCC or Clang with C11 support | Compiling | Any recent version |
| GNU Make or Ninja | Building | Make is the default |
| Bash and coreutils | `compile.sh` | Uses `nproc` and `tr` |
| ASan and UBSan runtimes | The `Memory` configuration | Shipped with GCC (`libasan`, `libubsan`) and Clang (compiler-rt). Some distributions package them separately |
| `llvm-symbolizer` (LLVM) | Readable sanitizer reports with Clang | Turns addresses into function, file and line. GCC's runtime has its own symbolizer and doesn't need it. If it isn't in your `PATH`, set `ASAN_SYMBOLIZER_PATH` |
| Premake 5 | Generating build files | Included in the repository as `premake5_v1.0.0`, nothing to install |

Optional:

- **clangd**, or any editor that reads `compile_commands.json`,
  which `compile.sh` generates on every run.
- **GDB**, for debugging. Every configuration except `Release`
  has debug symbols and keeps frame pointers.

## Building

Clone the repository, then run `compile.sh` from its root:

```sh
git clone <repository-url> vampengine
cd vampengine
./compile.sh gmake
```

`compile.sh` generates `compile_commands.json`, runs premake,
then builds. Some examples:

```sh
# Memory config, linux_x64 (the defaults)
./compile.sh gmake

./compile.sh gmake config=Release
./compile.sh ninja config=Debug

# Build with Clang; options after -- go to make
./compile.sh gmake config=Debug --cc=clang -- -j8

./compile.sh --help
```

Everything is built into `build/<config>_<platform>/`, for
example `build/memory_linux_x64/`. The generated `Makefile`s,
`*.ninja` files, `obj/` and `build/` are not tracked by git.

### Build configurations

| Configuration | Symbols | Optimized | Purpose |
| --- | --- | --- | --- |
| `Memory` (default) | yes | no | Debugging with AddressSanitizer and UndefinedBehaviorSanitizer |
| `Debug` | yes | no | Testing code logic |
| `Profiling` | yes | yes | Measuring performance |
| `Release` | no | yes | Shipping |

Each configuration also sets which log levels are compiled in:
everything in `Memory` and `Debug`, `INFO` and above in
`Profiling`, and `ERROR` and above in `Release`.

## Running

The executables find the engine library next to them, so they
can be started from any directory:

```sh
./build/memory_linux_x64/sandbox
```

`sandbox` is a small application linked against the engine, used
to try it out.

### Unit tests

```sh
# All tests
./build/memory_linux_x64/unittests

# One suite, or one test of a suite
./build/memory_linux_x64/unittests vamp_logger
./build/memory_linux_x64/unittests vamp_logger.formatting

./build/memory_linux_x64/unittests --help
```

The runner prints each test as it runs, the location and message
of every failed assertion, and a summary at the end.

## Repository architecture

The architecture is a work in progress; this section describes
what exists so far.

### Projects

| Project | Kind | Purpose |
| --- | --- | --- |
| `projects/vampengine` | Shared library | The engine |
| `projects/sandbox` | Console application | Tries out the engine |
| `projects/vamptest` | Static library | A small unit testing framework with automatic test registration |
| `projects/unittests` | Console application | The engine's tests, built with VampTest |

### Directory layout

```text
vampengine/
├── LICENSE.md          MIT license
├── compile.sh          build script
├── premake5.lua        workspace and configurations
├── vamp_common.lua     shared C11, warning and
│                       sanitizer settings
├── premake5_v1.0.0     premake binary
├── premake5_v1.0.0.LICENSE.txt
│                       premake's license
└── projects/
    ├── vampengine/
    │   ├── include/vampengine/   public headers
    │   └── src/                  sources
    ├── sandbox/src/
    ├── vamptest/
    │   ├── include/vamptest/
    │   └── src/
    └── unittests/src/            tests, mirroring
                                  the engine's folders
```

Each project has its own premake script, such as
`projects/vampengine/vampengine.lua`.

### Engine modules

| Module | Files | Contents |
| --- | --- | --- |
| `core` | `vamp_api.h`, `vamp_literals.h` | Platform and compiler detection, the export macro, compile-time guards, the struct type and version fields, the status codes and other constants, each in its own numeric range, C++ linkage for the public functions |
| `core/memory` | `vamp_memory.h` | Virtual memory straight from the OS: reserve private address space, commit parts of it with a protection (none, execute, read, read-write), decommit them to give the RAM back, and free the reservation. Lengths are rounded up to whole pages, and the page size can be queried. Linux only for now |
| `debug` | `vamp_logger.h`, `vamp_assert.h` | A logger with six levels, up to 64 combinable tags, colored output and a testing mode that captures lines for exact comparison. `VAMP_ASSERT`, which logs the failed condition with an optional message and aborts in Memory and Debug builds, and compiles to nothing in Profiling and Release |

Public headers are included relative to
`projects/vampengine/include/`:

```c
#include <vampengine/debug/vamp_logger.h>
```

## Credits

- [Premake](https://premake.github.io/), the build
  configuration tool. Copyright (c) 2003-2026 Jess Perkins and
  individual contributors. The Premake 5 binary included in
  this repository (`premake5_v1.0.0`) is distributed under the
  BSD 3-Clause license; see
  [premake5_v1.0.0.LICENSE.txt](premake5_v1.0.0.LICENSE.txt)
  for the full copyright notice, conditions and disclaimer.

## License

VampEngine is licensed under the [MIT License](LICENSE.md).
Copyright (c) 2026 Nikolaos Bampaliaris.

Third-party files in this repository keep their own licenses;
see [Credits](#credits).
