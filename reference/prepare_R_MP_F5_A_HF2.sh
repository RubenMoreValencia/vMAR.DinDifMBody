#!/bin/sh
# Stage only. Match installed libraries, never alter binaries or source package.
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
# Use the same flag on compilation and linkage, as CinEstArt configure does.
cat > "$pkg/src/Makevars" <<EOF
PKG_CPPFLAGS = -I"\$(VMAR_PREFIX)/include"
PKG_CFLAGS = -mmacosx-version-min=$target
PKG_LIBS = -mmacosx-version-min=$target -L"\$(VMAR_PREFIX)/lib" -lvmar_dindifmbody -Wl,-rpath,"\$(VMAR_PREFIX)/lib"
EOF
printf '%s\n' 'Installed library minimum macOS versions:' "$targets" 'Selected minimum:' "$target"
