# C++ Dev Container Starter

This repository is intended to be a clean starting point for C++ projects that should build the same way on any machine. It provides a VS Code dev container with a modern Linux toolchain, CMake presets for common build modes, and sanitizer presets for catching bugs early.

The sample program is intentionally small. It gives the project something real to compile and run while keeping the repository focused on the development environment.

## What's included

- Ubuntu 24.04 based dev container
- GCC, Clang, LLDB, GDB, CMake, Ninja, Git, clang-format, and clang-tidy
- VS Code extensions for C++, CMake Tools, and clangd
- CMake presets for debug, release, ASan + UBSan, TSan, and MSan builds
- A small threaded C++ example in `src/main.cpp`

## Open in the dev container

Open this folder in VS Code and choose **Dev Containers: Reopen in Container**. The container mounts the repository at `/workspace` and uses the `ubuntu` user.

After the container is built, configure and build with one of the presets below.

## Build presets

Configure and build the default debug preset:

```sh
cmake --preset debug
cmake --build --preset debug
./build/debug/demo
```

Other available presets:

```sh
cmake --preset release
cmake --build --preset release

cmake --preset asan-ubsan
cmake --build --preset asan-ubsan

cmake --preset tsan
cmake --build --preset tsan

cmake --preset msan
cmake --build --preset msan
```

## Sanitizer notes

The sanitizer presets are part of the starter because they make it easy to check memory, undefined behavior, and threading issues before a project grows.

AddressSanitizer and UndefinedBehaviorSanitizer are a good first check for most changes:

```sh
cmake --preset asan-ubsan
cmake --build --preset asan-ubsan
./build/asan-ubsan/demo
```

ThreadSanitizer needs the container runtime to allow TSAN to adjust its address-space layout. This repo's `.devcontainer/devcontainer.json` includes:

```json
{
    "runArgs": ["--security-opt=seccomp=unconfined"]
}
```

Without that setting, Clang's TSAN runtime can fail before `main()` with:

```text
ThreadSanitizer: CHECK failed: tsan_platform_linux.cpp:282 "((personality(old_personality | ADDR_NO_RANDOMIZE))) != ((-1))"
```

GCC's TSAN runtime may fail in the same environment with:

```text
FATAL: ThreadSanitizer: unexpected memory mapping
```

Those failures are runtime/container setup problems, not bugs in the demo code. If you change the container security setting, rebuild or reopen the container before rerunning the `tsan` preset.

## Starting a new project from this repo

Use this repository as a base, then replace the sample program with your own source layout as the project grows. A typical next step is to add `include/`, `tests/`, and more targets in `CMakeLists.txt`.

The existing presets are meant to stay useful as the project evolves. Add new presets only when they describe a real workflow you want to keep, such as a different compiler, toolchain file, or release configuration.

## Publishing to GitHub

For a brand-new GitHub repository, create the empty repository on GitHub first. Do not initialize it with a README, license, or `.gitignore` if you want this local project to become the first commit.
****
This starter includes a `.gitignore` for CMake build folders and common compiled artifacts, so generated files should stay out of the repository.

Then run these commands from the project root:

```sh
git init
git add .
git commit -m "Initial C++ dev container starter"
git branch -M main
git remote add origin https://github.com/YOUR-USER/YOUR-REPO.git
git push -u origin main
```

If `git remote add origin` says the remote already exists, update it instead:

```sh
git remote set-url origin https://github.com/YOUR-USER/YOUR-REPO.git
git push -u origin main
```

