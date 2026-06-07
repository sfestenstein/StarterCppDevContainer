FROM ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    gcc \
    g++ \
    clang \
    clang-format \
    clang-tidy \
    lldb \
    lld \
    llvm \
    cmake \
    ninja-build \
    gdb \
    git \
    libc++-dev \
    libc++abi-dev \
    && rm -rf /var/lib/apt/lists/*

USER ubuntu
WORKDIR /workspace
