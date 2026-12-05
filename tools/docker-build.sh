#!/bin/sh
# Run a command in the mm3d-build image with this repository at /src.
#   tools/docker-build.sh                      # open a shell
#   tools/docker-build.sh python3 compile.py
# The compiler is in tools_cache/ (tools/setup_toolchain.sh), inside the checkout.
set -eu
REPO=$(cd "$(dirname "$0")/.." && pwd)
IMAGE=${MM3D_IMAGE:-mm3d-build}
# Rebuild the image when docker/ changes (the Dockerfile or the pinned tools).
WANT=$(cat "$REPO/docker/Dockerfile" "$REPO/docker/requirements.txt" | cksum | cut -d' ' -f1)
HAVE=$(docker image inspect -f '{{ index .Config.Labels "mm3d.docker-hash" }}' "$IMAGE" 2>/dev/null || true)
if [ "$WANT" != "$HAVE" ]; then
    echo "docker-build: building $IMAGE (docker/ changed)" >&2
    docker build --platform linux/amd64 --label "mm3d.docker-hash=$WANT" -t "$IMAGE" "$REPO/docker" >&2
fi
MOUNTS="-v $REPO:/src"
# Pass the leak guard's base through (the pre-push hook sets it).
ENVS=""
if [ -n "${DIFF_BASE:-}" ]; then ENVS="-e DIFF_BASE=$DIFF_BASE"; fi
if [ $# -eq 0 ]; then set -- bash; fi
TTY=""
if [ -t 0 ] && [ -t 1 ]; then TTY="-it"; fi
# shellcheck disable=SC2086
exec docker run --rm $TTY --platform linux/amd64 $MOUNTS $ENVS -w /src "$IMAGE" "$@"
