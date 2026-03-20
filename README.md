# APImageFilters
APImageFilters is a high-performance, command-line C++ pipeline designed for both 2D image processing and 3D volumetric data analysis.

Built from the ground up with a modular architecture, it provides a comprehensive suite of tools for manipulating 2D images and parsing complex 3D scan data. Whether you need to apply a simple Gaussian blur to a photo, extract an XZ-slice from a directory of medical scans, or generate a Maximum Intensity Projection (MIP) with a chained Sobel edge-detection filter, this tool handles it all seamlessly in a single command.

## Installation instructions
(These instructions assume you have CMake and a C++ compiler installed)

First, clone the repository:

```bash
git clone XXX
cd APImageFilters
```

Then, create a build directory & cd into it:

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
cd build
cmake --build ../build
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

## Performance benchmarking

For the performance work on `HistogramFilter`, `GreyscaleFilter`,
`ThresholdFilter`, `BoxBlurFilter`, `MedianBlurFilter`, and `SaltPepperFilter`, the repo now includes a focused
benchmark target that compares the current implementation against preserved
pre-optimization baseline code paths in the same executable.

Build it with:

```bash
cmake --build build-release --target filter_speed_compare
```

Then run it from the project root so the bundled image paths resolve:

```bash
build-release/filter_speed_compare --repeats 5
```

The benchmark uses the repository fixtures in `Images/` and reports averaged
runtime for baseline vs current implementations, which makes it useful both for
regression checks and for documenting the impact of small optimisation commits.
The `--repeats` flag is optional, but it is useful when comparing slower
baseline paths such as the preserved median blur implementation.
For stochastic filters such as salt-and-pepper noise, the benchmark uses a
fixed RNG seed so the preserved baseline and current code path can be compared
byte-for-byte before the timings are reported.

For the edge-detection and projection optimisation work, the repository also
includes an `edge_projection_speed_compare` target. Like the earlier benchmark,
it compares the current code against preserved pre-optimisation implementations
inside the same executable so each commit can be checked for a concrete speedup
before deciding whether to keep or revert it.

Build and run it from the project root with:

```bash
cmake --build build-release --target edge_projection_speed_compare
build-release/edge_projection_speed_compare --repeats 8
```

For the sharpen and emboss optimisation work, the repository also includes an
`emboss_sharpen_speed_compare` target. It benchmarks both filters on the
bundled greyscale and RGBA fixtures, compares the current code against
preserved baseline implementations in the same executable, and fails if an
optimised path changes the pixel output.

Build and run it from the project root with:

```bash
cmake --build build-release --target emboss_sharpen_speed_compare
build-release/emboss_sharpen_speed_compare --repeats 8
```

## Usage instructions

The program should be called with command line options. These are explained in the [Command line options](command_line_options.md) file.

Some example commands are:
```bash
./APImageFilters -i ../Images/gracehopper.png -b 100 output/output.png
./APImageFilters -i ../Images/gracehopper.png -r Gaussian 5 2.0 output/output.png
./APImageFilters -i ../Images/gracehopper.png --emboss 2.5 NE HSV output/output.png
./APImageFilters -d ../Scans/TestVolume/vol -p MIP output/output.png
```
This project supports many image processing operations, which can also be found listed in the [Command line options](command_line_options.md) file.

For performance investigations on the volumetric blur filters, the repository
also includes a dedicated benchmark workflow under
`benchmarks/ct_blur/`. That benchmark exercises the 3D Gaussian and median
blur implementations on real scan stacks rather than synthetic fixtures.

## Running the Test Suite

This project additionally compiles a comprehensive suite of unit tests covering 2D filters, 3D projections, and edge-case handling. To run the tests, navigate to your `build` directory and use CTest:

```bash
cd build
ctest --output-on-failure --no-compress-output -T Test --output-junit test_results.xml
```

## Repository Documents

The root of the repository also includes the current project report in
`Report_Euler.pdf`, alongside the released project brief PDFs
`AdvProg_GroupProject_2026.pdf` and `AdvProg_ProjectBriefing_2026.pdf`.

### Generating Documentation
This project uses Doxygen for documentation. To regenerate the local HTML website, run the following command in the project root:
```bash
doxygen Doxyfile
```

## Acknowledgments
Image loading and saving is powered by the [stb_image and stb_image_write](https://github.com/nothings/stb) single-file public domain libraries for C/C++.
