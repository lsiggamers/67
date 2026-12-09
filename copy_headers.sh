#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
include_dir="$project_dir/include"

find_header() {
    local relative_path="$1"
    local root

    for root in /usr/local/include /usr/include; do
        if [[ -f "$root/$relative_path" ]]; then
            printf '%s\n' "$root/$relative_path"
            return 0
        fi
    done

    echo "Header not found: $relative_path" >&2
    return 1
}

find_nlohmann_dir() {
    local root

    for root in /usr/local/include /usr/include; do
        if [[ -d "$root/nlohmann" ]]; then
            printf '%s\n' "$root/nlohmann"
            return 0
        fi
    done

    echo "nlohmann directory not found in /usr/local/include or /usr/include." >&2
    return 1
}

raylib_header="$(find_header raylib.h)"
nlohmann_dir="$(find_nlohmann_dir)"

mkdir -p "$include_dir"
cp "$raylib_header" "$include_dir/raylib.h"
cp -a "$nlohmann_dir" "$include_dir/"

echo "Headers copied to $include_dir"