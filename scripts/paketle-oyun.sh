#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
VER="$(grep -oE 'VERSION [0-9]+\.[0-9]+\.[0-9]+' "$ROOT/CMakeLists.txt" | awk '{print $2}')"
BUILD="${1:-$ROOT/build}"
OUT_DIR="${2:-/tmp/yorunge-dist}"

if [[ ! -x "$BUILD/matematik" ]]; then
  echo "Hata: $BUILD icinde matematik bulunamadi." >&2
  exit 1
fi

mkdir -p "$OUT_DIR"
STAGE="$(mktemp -d)"
PKG="yorunge-lab-${VER}-Linux-x86_64"
mkdir -p "$STAGE/$PKG"
cp "$BUILD/matematik" "$STAGE/$PKG/yorunge-lab"
if [[ -d "$ROOT/assets" ]]; then
  cp -R "$ROOT/assets" "$STAGE/$PKG/assets"
fi
cp "$ROOT/README.md" "$STAGE/$PKG/"
tar -C "$STAGE" -czf "$OUT_DIR/${PKG}.tar.gz" "$PKG"
rm -rf "$STAGE"
echo "Paket olusturuldu: $OUT_DIR/${PKG}.tar.gz"
