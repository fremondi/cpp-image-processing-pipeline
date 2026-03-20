# APImageFilters
APImageFilters is a high-performance, command-line C++ pipeline designed for both 2D image processing and 3D volumetric data analysis.

Built from the ground up with a modular architecture, it provides a comprehensive suite of tools for manipulating 2D images and parsing complex 3D scan data. Whether you need to apply a simple Gaussian blur to a photo, extract an XZ-slice from a directory of medical scans, or generate a Maximum Intensity Projection (MIP) with a chained Sobel edge-detection filter, this tool handles it all seamlessly in a single command.

## Repository guide

- `src/`: core implementation for image filters, volume filters, projections, slices, and shared utilities
- `tests/`: unit and command-line test suites grouped by feature area
- `benchmarks/`: standalone performance harnesses for optimisation work
- `Images/`: bundled 2D image fixtures used by examples and benchmarks
- `Scans/`: bundled volume fixtures for tests, projections, and 3D benchmarks
- `command_line_options.md`: supported CLI flags and example commands
- `contributing.md`: team workflow and pull request expectations
- `references.md`: external sources used while implementing or documenting the project
- `Report_Euler.pdf`: current project report

## Installation instructions

These instructions assume you have CMake and a C++ compiler installed.

First, clone the repository:

```bash
git clone <repository-url>
cd advanced-programming-group-euler
```

Then configure a build directory:

```bash
cmake -S . -B build
```

If you need to override the compiler on macOS, configure CMake with explicit
compiler variables:

```bash
CC=gcc-15 CXX=gcc-15 cmake -S . -B build
```

On Windows, Linux, or WSL, the default configure command above is usually
enough.

Finally, build the project:

```bash
cmake --build build
```

## Test Suites

The default `ctest` run keeps the command-line coverage lightweight so local
development stays fast.

If you want to enable the more computationally expensive command tests, turn on
the extended suite when configuring CMake:

```bash
cmake -S . -B build -DAP_ENABLE_EXTENDED_CMD_TESTS=ON
ctest --test-dir build -L extended
```

That extended label now covers both heavier stress-style workloads and a few
adversarial CLI combinations, such as noisy argument lists and post-processing
applied after volume projections or slices.

The regular smoke-level command tests can still be run with:

```bash
ctest --test-dir build -L smoke
```

## Performance benchmarking

The repository contains several standalone benchmark entry points. Their current
names are descriptive and mostly consistent: each one states the feature area
it measures and whether it compares runtime. The only weak spot is discoverability,
so the list below makes each harness easier to find.

- `filter_speed_compare`: compares preserved baseline and current implementations for `HistogramFilter`, `GreyscaleFilter`, `ThresholdFilter`, `BoxBlurFilter`, `MedianBlurFilter`, and `SaltPepperNoise`
- `edge_projection_speed_compare`: compares preserved baseline and current implementations for edge detection and projection paths
- `emboss_sharpen_speed_compare`: compares preserved baseline and current implementations for emboss, sharpen, and shared convolution work
- `benchmarks/ct_blur/blur3d_benchmark.cpp`: benchmarks 3D Gaussian and median blur on real scan stacks and writes CSV output
- `benchmarks/ct_blur/USAGE.md`: explains the 3D blur benchmark workflow and generated plots

### 2D/Projection benchmark targets

For the performance work on `HistogramFilter`, `GreyscaleFilter`,
`ThresholdFilter`, `BoxBlurFilter`, `MedianBlurFilter`, and `SaltPepperNoise`,
the repo includes a focused benchmark target that compares the current
implementation against preserved pre-optimisation baseline code paths in the
same executable.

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

### 3D blur benchmark workflow

For performance investigations on the volumetric blur filters, the repository
also includes a dedicated benchmark workflow under `benchmarks/ct_blur/`.
That harness exercises the 3D Gaussian and median blur implementations on real
scan stacks rather than synthetic fixtures and produces CSV and SVG outputs for
reporting. See `benchmarks/ct_blur/USAGE.md` for the complete workflow.

## Usage instructions

The program is driven entirely through command-line options. The full flag list
and more complete examples are documented in [command_line_options.md](command_line_options.md).

Some example commands are:

```bash
./APImageFilters -i ../Images/gracehopper.png -b 100 output/output.png
./APImageFilters -i ../Images/gracehopper.png -r Gaussian 5 2.0 output/output.png
./APImageFilters -i ../Images/gracehopper.png --emboss 2.5 NE HSV output/output.png
./APImageFilters -d ../Scans/TestVolume/vol -p MIP output/output.png
```
This project supports chained 2D filters, 3D blur-plus-slice workflows, and 3D
projection pipelines. The command reference also documents optional volume
range selection and projection modes.

## Running the Test Suite

This project compiles unit and command-line tests covering 2D filters, 3D
volume operations, projections, and edge cases. Run the default suite with:

```bash
ctest --test-dir build --output-on-failure
```

## Repository Documents

The root of the repository includes the current report in `Report_Euler.pdf`,
alongside the released brief PDFs `AdvProg_GroupProject_2026.pdf` and
`AdvProg_ProjectBriefing_2026.pdf`. Supporting written documentation also
includes:

- `command_line_options.md` for CLI behaviour
- `contributing.md` for team workflow
- `references.md` for source tracking
- `src/Image/Image.md` and `src/Volume/Volume.md` for implementation notes on core data structures

### Generating Documentation

This project uses Doxygen for API documentation. To regenerate the local HTML
site from the project root, run:

```bash
doxygen Doxyfile
```

## Acknowledgments
Image loading and saving is powered by the [stb_image and stb_image_write](https://github.com/nothings/stb) single-file public domain libraries for C/C++.
