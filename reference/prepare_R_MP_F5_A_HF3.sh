#!/bin/sh
# Stage only. Generate isolated user Makevars; never modify package Makevars or binaries.
set -eu
prefix=$1
pkg=$2
case "$prefix" in *[!a-zA-Z0-9_./-]*) echo 'Unsupported prefix characters' >&2; exit 1;; esac
test -f "$pkg/src/Makevars"
targets=$(
  for name in numalg geoalgspa cinestart dindifmbody; do
    info=$(/usr/bin/otool -l "$prefix/lib/libvmar_$name.dylib") || exit 1
    printf '%s\n' "$info" | awk '
      $1=="cmd" { kind=$2 }
      kind=="LC_BUILD_VERSION" && $1=="minos" {print $2; found=1}
      kind=="LC_VERSION_MIN_MACOSX" && $1=="version" {print $2; found=1}
      END {if (!found) exit 1}' || exit 1
  done
) || { echo 'Cannot inspect installed dylibs' >&2; exit 1; }
target=$(printf '%s\n' "$targets" | awk -F. '
  /^[0-9]+\.[0-9]+(\.[0-9]+)?$/ {
    v=$1*1000000+$2*1000+$3
    if (!found || v>max) {max=v; best=$0; found=1}
  }
  END {if (!found) exit 1; print best}') || exit 1
# The package Makevars remains portable. Apply local flags via R_MAKEVARS_USER.
user_makevars=$3
cat > "$user_makevars" <<EOF
override CFLAGS += -mmacosx-version-min=$target
override LDFLAGS += -mmacosx-version-min=$target
EOF
printf '%s\n' 'Installed library minimum macOS versions:' "$targets" 'Selected minimum:' "$target"
