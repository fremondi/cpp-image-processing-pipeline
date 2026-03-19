#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="$ROOT_DIR/benchmarks/ct_blur/build"
RESULT_DIR="$ROOT_DIR/benchmarks/ct_blur/results"
BINARY="$BUILD_DIR/blur3d_benchmark"
LEGACY_SVG_PATH="$RESULT_DIR/blur3d_runtime.svg"
DEFAULT_SIZES="2,4,8,16,32,64,128,256"
OPENMP_FLAGS=()

if g++ -fopenmp -x c++ - -o /dev/null <<< 'int main() { return 0; }' >/dev/null 2>&1; then
  OPENMP_FLAGS=(-fopenmp)
fi

mkdir -p "$BUILD_DIR" "$RESULT_DIR"
rm -f "$LEGACY_SVG_PATH"

# Keep compilation explicit so the benchmark stays decoupled from the main
# project targets and can evolve without touching the production CMake setup.
g++ \
  -std=c++20 \
  -O3 \
  "${OPENMP_FLAGS[@]}" \
  -I"$ROOT_DIR/src" \
  "$ROOT_DIR/benchmarks/ct_blur/blur3d_benchmark.cpp" \
  "$ROOT_DIR/src/Image/Image.cpp" \
  "$ROOT_DIR/src/Utils/stb_image_impl.cpp" \
  "$ROOT_DIR/src/Volume/Volume.cpp" \
  "$ROOT_DIR/src/Utils/hist_median.cpp" \
  "$ROOT_DIR/src/Filters/volume_filters/MedianBlur3D.cpp" \
  "$ROOT_DIR/src/Filters/volume_filters/VolumeGaussianBlurFilter.cpp" \
  -o "$BINARY"

USER_ARGS=("$@")
HAS_SIZES=0
for ((i = 0; i < ${#USER_ARGS[@]}; ++i)); do
  if [[ "${USER_ARGS[i]}" == "--sizes" ]]; then
    HAS_SIZES=1
    break
  fi
done

if [[ "$HAS_SIZES" -eq 0 ]]; then
  USER_ARGS+=("--sizes" "$DEFAULT_SIZES")
fi

declare -a DATASETS=(
  "confuciusornis|Scans/confuciusornis/confuYZ"
  "fracture|Scans/fracture/granite1_"
)

for dataset in "${DATASETS[@]}"; do
  IFS='|' read -r name prefix <<< "$dataset"
  csv_path="$RESULT_DIR/${name}_blur3d_runtime.csv"
  svg_edge_path="$RESULT_DIR/${name}_blur3d_runtime_by_edge.svg"
  svg_voxels_path="$RESULT_DIR/${name}_blur3d_runtime_by_voxels.svg"

  "$BINARY" "${USER_ARGS[@]}" --volume-prefix "$ROOT_DIR/$prefix" --output "$csv_path"
  python3 "$ROOT_DIR/benchmarks/ct_blur/plot_blur3d.py" \
    "$csv_path" \
    "$svg_edge_path" \
    --dataset-label "$name"
  python3 "$ROOT_DIR/benchmarks/ct_blur/plot_blur3d.py" \
    "$csv_path" \
    "$svg_voxels_path" \
    --x-field total_voxels \
    --dataset-label "$name"

  printf '%s CSV: %s\n' "$name" "$csv_path"
  printf '%s SVG (edge): %s\n' "$name" "$svg_edge_path"
  printf '%s SVG (voxels): %s\n' "$name" "$svg_voxels_path"
done
