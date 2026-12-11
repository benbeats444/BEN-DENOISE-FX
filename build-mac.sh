#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
: "${AESDK_ROOT:?Set AESDK_ROOT to the unpacked Adobe After Effects SDK directory}"
H=$(find "$AESDK_ROOT" -name AE_Effect.h -print -quit); test -n "$H"; H=$(dirname "$H")
U=$(find "$AESDK_ROOT" -name Param_Utils.h -print -quit); test -n "$U"; U=$(dirname "$U")
R=$(find "$AESDK_ROOT" -name AE_General.r -print -quit); test -n "$R"; R=$(dirname "$R")
P=dist/BenDenoise.plugin/Contents
mkdir -p "$P/MacOS" "$P/Resources"
xcrun clang++ -std=c++17 -O3 -arch arm64 -mmacosx-version-min=11.0 -bundle -I"$H" -I"$H/SP" -I"$U" BenDenoise.cpp -o "$P/MacOS/BenDenoise"
xcrun Rez -useDF -d AE_OS_MAC=1 -i "$H" -i "$R" BenDenoisePiPL.r -o "$P/Resources/BenDenoise.rsrc"
cat > "$P/Info.plist" <<'PLIST'
<?xml version="1.0" encoding="UTF-8"?><!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd"><plist version="1.0"><dict><key>CFBundleExecutable</key><string>BenDenoise</string><key>CFBundleIdentifier</key><string>org.benfx.denoise</string><key>CFBundleName</key><string>BEN DENOISE</string><key>CFBundlePackageType</key><string>eFKT</string><key>CFBundleVersion</key><string>1</string><key>CFBundleShortVersionString</key><string>0.1</string></dict></plist>
PLIST
printf 'eFKTFXTC' > "$P/PkgInfo"
codesign --force --sign - dist/BenDenoise.plugin
codesign --verify --strict dist/BenDenoise.plugin
file "$P/MacOS/BenDenoise"
ditto -c -k --keepParent dist/BenDenoise.plugin dist/BenDenoise-arm64.zip
