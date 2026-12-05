# Build environment for mm3d-decomp. Tools only: your code.bin and the compiler
# (tools/setup_toolchain.sh, into tools_cache/) live in the mounted checkout and
# are never baked into this image.
#
#   docker build --platform linux/amd64 -t mm3d-build docker/
FROM --platform=linux/amd64 ubuntu:24.04

ARG WIBO_VERSION=1.2.0
ARG WIBO_SHA256=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304
ARG OBJDIFF_VERSION=v3.8.3
ARG OBJDIFF_SHA256=e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008
ARG CTRTOOL_VERSION=ctrtool-v1.3.0
ARG CTRTOOL_SHA256=f553194b0ab2b539457160231cf5651c554e148f17ec960fae63424e82582aa8

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
        ca-certificates curl unzip git \
        cmake ninja-build make \
        python3 python3-git python3-pip \
        binutils-arm-none-eabi \
        g++ \
    && rm -rf /var/lib/apt/lists/*

# wibo: runs the 32-bit Windows ARM compiler tools (armcc, armasm, armlink, fromelf).
RUN curl -fsSL -o /usr/local/bin/wibo \
        https://github.com/decompals/wibo/releases/download/${WIBO_VERSION}/wibo-i686 \
    && echo "${WIBO_SHA256}  /usr/local/bin/wibo" | sha256sum -c - \
    && chmod +x /usr/local/bin/wibo

# objdiff-cli: per-unit diffs and the progress report.
RUN curl -fsSL -o /usr/local/bin/objdiff-cli \
        https://github.com/encounter/objdiff/releases/download/${OBJDIFF_VERSION}/objdiff-cli-linux-x86_64 \
    && echo "${OBJDIFF_SHA256}  /usr/local/bin/objdiff-cli" | sha256sum -c - \
    && chmod +x /usr/local/bin/objdiff-cli

# ctrtool: reads 3DS cartridge images.
RUN curl -fsSL -o /tmp/ctrtool.zip \
        https://github.com/3DSGuy/Project_CTR/releases/download/${CTRTOOL_VERSION}/${CTRTOOL_VERSION}-ubuntu_x86_64.zip \
    && echo "${CTRTOOL_SHA256}  /tmp/ctrtool.zip" | sha256sum -c - \
    && unzip -o /tmp/ctrtool.zip -d /usr/local/bin \
    && chmod +x /usr/local/bin/ctrtool && rm /tmp/ctrtool.zip

# Formatters, linters and the test runner, pinned (tools/check.py checks the versions).
COPY requirements.txt /tmp/requirements.txt
RUN pip3 install --no-cache-dir --break-system-packages -r /tmp/requirements.txt && rm /tmp/requirements.txt

# The checkout is mounted at /src and owned by your user, not root: let git read it.
RUN git config --system --add safe.directory /src

WORKDIR /src
