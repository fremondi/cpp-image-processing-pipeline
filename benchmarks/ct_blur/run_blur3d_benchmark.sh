#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="$ROOT_DIR/benchmarks/ct_blur/build"
RESULT_DIR="$ROOT_DIR/benchmarks/ct_blur/results"
BINARY="$BUILD_DIR/blur3d_benchmark"
CSV_PATH="$RESULT_DIR/blur3d_runtime.csv"
SVG_EDGE_PATH="$RESULT_DIR/blur3d_runtime_by_edge.svg"
SVG_VOXELS_PATH="$RESULT_DIR/blur3d_runtime_by_voxels.svg"
LEGACY_SVG_PATH="$RESULT_DIR/blur3d_runtime.svg"

mkdir -p "$BUILD_DIR" "$RESULT_DIR"
rm -f "$LEGACY_SVG_PATH"

# Keep compilation explicit so the benchmark stays decoupled from the main
# project targets and can evolve without touching the production CMake setup.
g++ \
  -std=c++20 \
  -O3 \
  -I"$ROOT_DIR/src" \
  "$ROOT_DIR/benchmarks/ct_blur/blur3d_benchmark.cpp" \
  "$ROOT_DIR/src/Image/Image.cpp" \
  "$ROOT_DIR/src/Utils/stb_image_impl.cpp" \
  "$ROOT_DIR/src/Volume/Volume.cpp" \
  "$ROOT_DIR/src/Utils/hist_median.cpp" \
  "$ROOT_DIR/src/Filters/volume_filters/MedianBlur3D.cpp" \
  "$ROOT_DIR/src/Filters/volume_filters/VolumeGaussianBlurFilter.cpp" \
  -o "$BINARY"

"$BINARY" "$@"
python3 "$ROOT_DIR/benchmarks/ct_blur/plot_blur3d.py" "$CSV_PATH" "$SVG_EDGE_PATH"
python3 "$ROOT_DIR/benchmarks/ct_blur/plot_blur3d.py" "$CSV_PATH" "$SVG_VOXELS_PATH" --x-field total_voxels

printf 'CSV: %s\n' "$CSV_PATH"
printf 'SVG (edge): %s\n' "$SVG_EDGE_PATH"
printf 'SVG (voxels): %s\n' "$SVG_VOXELS_PATH"
