# APImageFilters
Advanced Programming Image Filters Project

## Installation instructions

First, clone the repository:

```bash
git clone XXX
cd APImageFilters
```

Install cmake and a C++ compiler if you don't already have them. On MacOS, you can install them with Homebrew. This should get you the `gcc v15` compilers on MacOS (March 2026):

```bash
brew install cmake
brew install gcc
```

On Windows/WSL, you can install with `apt`. This should get you the `gcc v13` compilers on Ubuntu 24.04 (March 2026)

```bash
sudo apt install build-essential cmake gdb
```

Then, create a build directory cd into it:

```bash
mkdir build
cd build
```

On MacOS, we need to define the correct `gcc` compiler:
```bash
CC=gcc-15 CXX=gcc-15 cmake ..
```

On Windows/WSL, we can just run:
```bash
cmake ..
```

Finally, from inside the build directory, compile the project:

```bash
cmake
```

## Test Suites

The default `ctest` run keeps the command-line coverage lightweight so local
development stays fast.

If you want to enable the more computationally expensive command tests, turn on
the extended suite when configuring CMake:

```bash
cmake -DAP_ENABLE_EXTENDED_CMD_TESTS=ON ..
ctest -L extended
```

That extended label now covers both heavier stress-style workloads and a few
adversarial CLI combinations, such as noisy argument lists and post-processing
applied after volume projections or slices.

The regular smoke-level command tests can still be run with:

```bash
ctest -L smoke
```

## Usage instructions

The program should be called with command line options. These are explained in the [Command line options](command_line_options.md) file.
