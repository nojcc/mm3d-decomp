#!/bin/sh
# Run a command in the mm3d-build image with this repository at /src.
#   tools/docker-build.sh                      # open a shell
#   tools/docker-build.sh cmake --build build -t check
# Set ARMCC_DIR to your compiler install to mount it at /compiler (read-only).
set -eu
REPO=$(cd "$(dirname "$0")/.." && pwd)
IMAGE=${MM3D_IMAGE:-mm3d-build}
if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform linux/amd64 -t "$IMAGE" "$REPO/docker"
fi
MOUNTS="-v $REPO:/src"
if [ -n "${ARMCC_DIR:-}" ]; then
    MOUNTS="$MOUNTS -v $ARMCC_DIR:/compiler:ro"
fi
if [ $# -eq 0 ]; then set -- bash; fi
TTY=""
if [ -t 0 ] && [ -t 1 ]; then TTY="-it"; fi
# shellcheck disable=SC2086
exec docker run --rm $TTY --platform linux/amd64 $MOUNTS -w /src "$IMAGE" "$@"
