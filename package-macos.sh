#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
fail() { printf 'Error: %s\n' "$*" >&2; exit 1; }
[[ $(uname -s) == Darwin ]] || fail 'macOS required'
arch=$(uname -m)
[[ $arch == arm64 ]] || fail 'This release requires Apple Silicon'
build="build/macos-$arch"
app="$build/LittleWorld.app"
bin="$app/Contents/MacOS/LittleWorld"
raylib="$build/_deps/raylib-src"
[[ -f "$bin" ]] || fail 'Run bash build-macos.sh first'
[[ $(lipo -archs "$bin") == arm64 ]] || fail 'Expected ARM64 executable'
version=$(/usr/libexec/PlistBuddy -c 'Print :CFBundleShortVersionString' "$app/Contents/Info.plist")
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || fail 'Invalid bundle version'
minos=$(vtool -show-build "$bin" | awk '$1 == "minos" {print $2}')
[[ $minos == 11.0 ]] || fail "Expected deployment target 11.0, found $minos"
for f in LICENSE LICENSE-PolyForm.md README.md THIRD_PARTY_NOTICES.txt "$raylib/LICENSE"; do
    [[ -f "$f" ]] || fail "Missing $f"
done
[[ -d "$raylib/src" ]] || fail 'Missing raylib sources'
name="LittleWorld-$version-macOS-$arch.dmg"
work=$(mktemp -d "$PWD/build/package-macos.XXXXXX")
trap 'rm -rf "$work"' EXIT
stage="$work/stage"
mkdir -p "$stage/Documentation" "$work/raylib"
ditto "$app" "$stage/LittleWorld.app"
codesign --force --sign - "$stage/LittleWorld.app"
codesign --verify --deep --strict --verbose=2 "$stage/LittleWorld.app"
ln -s /Applications "$stage/Applications"
cp LICENSE LICENSE-PolyForm.md README.md THIRD_PARTY_NOTICES.txt "$stage/Documentation/"
cp "$raylib/LICENSE" "$work/raylib/"
ditto "$raylib/src" "$work/raylib/src"
ditto -c -k "$work/raylib" "$stage/Documentation/raylib-5.5-components.zip"
{
    printf 'LittleWorld %s — Apple Silicon (ARM64)\n\n' "$version"
    cat <<'EOF'
INSTALLATION
Drag LittleWorld.app into Applications and open it there.
If macOS blocks the app, verify its official source, then use
Privacy & Security > Open Anyway, if available (Security & Privacy
on older macOS versions).
Fn + F1: controls (or F1 if standard function keys are enabled).
Hold Esc for 3 seconds to exit.
Ad-hoc signed, not notarized. No internet required to play.
Minimum target: macOS 11.0; older-system compatibility not yet verified.

УСТАНОВКА
Перетащите LittleWorld.app в папку «Программы» и запустите оттуда.
Если macOS блокирует запуск, проверьте источник приложения и используйте
«Всё равно открыть» в настройках безопасности, если кнопка доступна.
Fn + F1: подсказка (или F1, если включены стандартные функциональные клавиши).
Удерживайте Esc 3 секунды для выхода.
Приложение не нотарифицировано Apple. Интернет для игры не нужен.
Целевая версия macOS 11.0; запуск на старых системах пока не проверен.

Official website: https://ankikur.github.io/LittleWorld/
Copyright (C) 2026 AnkiKur
EOF
} > "$stage/Documentation/INSTALL-macOS.txt"
hdiutil create -volname "LittleWorld $version" -srcfolder "$stage" -fs HFS+ -format UDZO -imagekey zlib-level=9 "$work/$name"
hdiutil verify "$work/$name"
(cd "$work" && shasum -a 256 "$name" > "$name.sha256" && shasum -a 256 -c "$name.sha256")
mv -f "$work/$name" "build/$name"
mv -f "$work/$name.sha256" "build/$name.sha256"
ls -lh "build/$name" "build/$name.sha256"
printf '\nPackage ready: build/%s\n' "$name"
