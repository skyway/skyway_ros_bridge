#!/bin/bash
set -euo pipefail

cd `dirname $0`

VERSION="v3.2.0"
BASE_URL="https://github.com/skyway/linux-sdk/releases/download/${VERSION}"

arch="$(uname -m)"
case "${arch}" in
  x86_64|amd64)  zip_name="skyway-libs-amd64.zip" ;;
  aarch64|arm64) zip_name="skyway-libs-aarch64.zip" ;;
  *) echo "Unsupported architecture: ${arch}" >&2; exit 1 ;;
esac

echo "Downloading SkyWay Linux SDK: version=${VERSION}, filename=${zip_name}"

tmpdir="$(mktemp -d)"
trap 'rm -rf "${tmpdir}"' EXIT

curl -fL -o "${tmpdir}/${zip_name}" "${BASE_URL}/${zip_name}"
unzip "${tmpdir}/${zip_name}" -d "${tmpdir}"

DEST_DIR="../src/skyway_ros_bridge/libs"
mkdir -p "${DEST_DIR}"
mv -f "${tmpdir}/libs/libskyway-linux-core.a" "${DEST_DIR}/"
mv -f "${tmpdir}/libs/libskyway-linux-room.a" "${DEST_DIR}/"

echo "Download completed."
