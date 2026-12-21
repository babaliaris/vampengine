#!/usr/bin/env bash
set -euo pipefail

# Wrapper for a specific premake binary version: generates
# compile_commands.json, runs premake, then builds. See --help.

EXECUTE_PREMAKE=./premake5_v1.0.0
DEFAULT_CONFIG=Memory
DEFAULT_PLATFORM=linux_x64

usage() {
    cat <<EOF
Usage: $0 [action] [options] [premake options...] [-- build tool options...]

Generates compile_commands.json, runs premake, then builds.

Actions (default: gmake):
  gmake*             Generate Makefiles, then run make
  ninja              Generate Ninja files, then run ninja
  <other>            Run premake only, no build step

Options (a leading -- is optional, except for --help):
  config=<name>      Configuration to build (default: $DEFAULT_CONFIG)
  platform=<name>    Platform (default: $DEFAULT_PLATFORM; use platform= for none)
  build-dir=<dir>    Folder with the generated Makefile/build.ninja (default: .)
  -h, --help         Show this help

Write config and platform exactly as in premake5.lua (case-sensitive).
For premake's own options, run: $EXECUTE_PREMAKE --help

Examples:
  $0 gmake config=Release
  $0 ninja config=Release platform=$DEFAULT_PLATFORM
  $0 gmake config=Debug --cc=clang -- -j8
EOF
}

if (($# == 0)); then
    usage >&2
    exit 1
fi

config=$DEFAULT_CONFIG
platform=$DEFAULT_PLATFORM
build_dir=.
action=
premake_args=()
build_args=()

while (($#)); do
    case "$1" in
        -h|--help) usage; exit 0 ;;
        config=*|--config=*)       config=${1#*=} ;;
        platform=*|--platform=*)   platform=${1#*=} ;;
        build-dir=*|--build-dir=*) build_dir=${1#*=} ;;
        --) shift; build_args=("$@"); break ;;
        *)
            # The first argument that isn't an option is the premake action.
            if [[ -z $action && $1 != -* ]]; then action=$1; fi
            premake_args+=("$1")
            ;;
    esac
    shift
done

if [[ -z $action ]]; then
    action=gmake
    premake_args=(gmake ${premake_args[@]+"${premake_args[@]}"})
fi

# premake: --cc-config=Release --cc-platform=x64
cc_args=("--cc-config=$config")
if [[ -n $platform ]]; then cc_args+=("--cc-platform=$platform"); fi

# ninja: Release_x64 (a target name)
target=$config${platform:+_$platform}

"$EXECUTE_PREMAKE" compilecommands "${cc_args[@]}"
"$EXECUTE_PREMAKE" ${premake_args[@]+"${premake_args[@]}"}

case "$action" in
    gmake*)
        # make: config=release_x64 (lowercase, spaces become underscores)
        make_config=$(printf '%s' "$target" | tr '[:upper:] ' '[:lower:]_')
        build_cmd=(make -C "$build_dir" "-j$(nproc)" "config=$make_config")
        ;;
    ninja)
        build_cmd=(ninja -C "$build_dir" "$target")
        ;;
    *)
        echo "No build step for premake action '${action:-none}', skipping build."
        exit 0
        ;;
esac

build_cmd+=(${build_args[@]+"${build_args[@]}"})
echo "Running: ${build_cmd[*]}"
exec "${build_cmd[@]}"
