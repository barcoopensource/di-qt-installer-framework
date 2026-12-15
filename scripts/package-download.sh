#!/bin/bash
set -e # Error handling mechanism inside this script

ROOT=$(dirname "$(dirname "${BASH_SOURCE[@]}")")
PKG="$ROOT/package"

REPO="barcoopensource/di-qif-helper"
VERSION="1.0.2"
QT_STAT_ASSET="static-qt-660.zip"
BZIP2_ASSET="bzip2.zip"
XZ_ASSET="xz.zip"
ZLIB_ASSET="zlib.zip"
OPENSSL_ASSET="openssl.zip"

QT_STAT_PKG="$PKG/qt-static-6.6.0"
QT_JOM_PKG="$PKG/jom"
BZIP2_PKG="$PKG/bzip2"
XZ_PKG="$PKG/xz"
ZLIB_PKG="$PKG/zlib"
OPENSSL_PKG="$PKG/openssl"

SEVEN_ZIP="/c/Program Files/7-Zip/7z.exe"
if [[ ! -x "$SEVEN_ZIP" ]]; then
    echo "7-Zip not found at $SEVEN_ZIP" >&2
    exit 1
fi

extract_package() {
    local archive destination
    archive=$(cygpath -aw "$1")
    destination=$(cygpath -aw "$2")
    "$SEVEN_ZIP" x "$archive" "-o$destination" -y
}

echo "Cleanup previous build"
rm -rf "$QT_STAT_PKG"
rm -rf "$QT_JOM_PKG"
rm -rf "$BZIP2_PKG"
rm -rf "$XZ_PKG"
rm -rf "$ZLIB_PKG"
rm -rf "$OPENSSL_PKG"
mkdir -p "$PKG"


echo "Fetching jom package"
curl -L -o "$QT_JOM_PKG.zip" "https://download.qt.io/official_releases/jom/jom.zip"

echo "Fetching Qt_Static-6.6.0 package"
gh release download --repo "$REPO" "$VERSION" \
    --pattern "$QT_STAT_ASSET" --output "$QT_STAT_PKG.zip"
	
echo "Fetching bzip2 package"
gh release download --repo "$REPO" "$VERSION" \
    --pattern "$BZIP2_ASSET" --output "$BZIP2_PKG.zip"
	
echo "Fetching xz package"
gh release download --repo "$REPO" "$VERSION" \
    --pattern "$XZ_ASSET" --output "$XZ_PKG.zip"

echo "Fetching zlib package"
gh release download --repo "$REPO" "$VERSION" \
    --pattern "$ZLIB_ASSET" --output "$ZLIB_PKG.zip"

echo "Fetching OpenSSL package"
gh release download --repo "$REPO" "$VERSION" \
    --pattern "$OPENSSL_ASSET" --output "$OPENSSL_PKG.zip"

echo "Extracting packages"
extract_package "$QT_STAT_PKG.zip" "$QT_STAT_PKG"
extract_package "$QT_JOM_PKG.zip" "$QT_JOM_PKG"
extract_package "$BZIP2_PKG.zip" "$BZIP2_PKG"
extract_package "$XZ_PKG.zip" "$XZ_PKG"
extract_package "$ZLIB_PKG.zip" "$ZLIB_PKG"
extract_package "$OPENSSL_PKG.zip" "$OPENSSL_PKG"