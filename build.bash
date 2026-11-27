#!/usr/bin/env bash
set -euo pipefail

if [[ ${1:-} == --help || ${1:-} == -h ]]; then
    printf 'Usage: bash build.bash [source ...]\n'
    printf 'With no arguments, build each C and C++ source in the project.\n'
    exit 0
fi

project_dir=$(cd -P -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd -- "$project_dir"

toolchain_bin="$project_dir/../../winlibs/mingw64/bin"
if [[ -d $toolchain_bin ]]; then
    export PATH="$toolchain_bin:$PATH"
fi

if (( $# )); then
    sources=("$@")
else
    shopt -s globstar nullglob
    sources=(**/*.c **/*.cc **/*.cpp **/*.cxx **/*.c++ **/*.C)
fi

declare -A targets=()
status=0
built=0
for source in "${sources[@]}"; do
    if (( $# == 0 )) && [[ $source == build/* ]]; then
        continue
    fi

    source=${source//\\//}
    if [[ ! -f $source ]]; then
        printf 'Source file not found: %s\n' "$source" >&2
        status=1
        continue
    fi

    source_dir=$(cd -P -- "$(dirname -- "$source")" && pwd)
    if [[ $source_dir != "$project_dir" && $source_dir != "$project_dir/"* ]]; then
        printf 'Source file is outside the project: %s\n' "$source" >&2
        status=1
        continue
    fi

    source="$source_dir/${source##*/}"
    relative_source=${source#"$project_dir/"}
    case "$relative_source" in
        *.c) compiler=(gcc -std=c17) ;;
        *.cc|*.cpp|*.cxx|*.c++|*.C) compiler=(g++ -std=c++17) ;;
        *)
            printf 'Unsupported source file: %s\n' "$relative_source" >&2
            status=1
            continue
            ;;
    esac

    output="build/${relative_source%.*}.exe"
    output_key=${output,,}
    if [[ ${targets[$output_key]+set} ]]; then
        if [[ ${targets[$output_key]} != "$relative_source" ]]; then
            printf 'Output %s is shared by %s and %s\n' "$output" "${targets[$output_key]}" "$relative_source" >&2
            status=1
        fi
        continue
    fi
    targets[$output_key]=$relative_source

    mkdir -p -- "${output%/*}"
    if "${compiler[@]}" "$source" -o "$output"; then
        printf 'Built %s\n' "$output"
        built=$((built + 1))
    else
        status=1
    fi
done

if (( built == 0 && status == 0 )); then
    printf 'No C or C++ sources found.\n' >&2
    exit 1
fi
exit "$status"
