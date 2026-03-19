# CT Blur Benchmark Usage

This folder benchmarks real scan stacks from `Scans/confuciusornis` and `Scans/fracture`
rather than a synthetic volume.

The benchmark loads each scan stack, extracts centered cubic crops with increasing edge lengths,
and generates separate edge-space and voxel-space plots for each dataset.

The current 3D median blur implementation is optimized for 8-bit scan data by
accumulating the neighbourhood histogram directly, which avoids building a
temporary voxel window before selecting the median.
For each output row it now slides that histogram across the x axis, so the
filter updates only the outgoing and incoming voxel columns instead of
recounting the full neighbourhood at every x position.

The 3D Gaussian blur keeps its separable X/Y/Z structure, but now reuses
intermediate scratch volumes across passes so benchmark results better reflect
the filter arithmetic instead of repeated allocation overhead.
It also uses dedicated interior fast paths so most voxels avoid per-sample
boundary clamping and only true border regions pay that cost.

## Files

- `blur3d_benchmark.cpp`: runs Gaussian and median 3D blur timings and writes a CSV file
- `run_blur3d_benchmark.sh`: compiles the benchmark and generates fresh results
- `plot_blur3d.py`: turns the CSV into SVG log-log plots without third-party Python packages

## Typical usage

```bash
bash benchmarks/ct_blur/run_blur3d_benchmark.sh
```

That generates:

- `benchmarks/ct_blur/results/confuciusornis_blur3d_runtime.csv`
- `benchmarks/ct_blur/results/confuciusornis_blur3d_runtime_by_edge.svg`
- `benchmarks/ct_blur/results/confuciusornis_blur3d_runtime_by_voxels.svg`
- `benchmarks/ct_blur/results/fracture_blur3d_runtime.csv`
- `benchmarks/ct_blur/results/fracture_blur3d_runtime_by_edge.svg`
- `benchmarks/ct_blur/results/fracture_blur3d_runtime_by_voxels.svg`

To override the measured cube sizes or repetition count:

```bash
bash benchmarks/ct_blur/run_blur3d_benchmark.sh --repeats 5
```

If you want to regenerate only one plot style manually:

```bash
python3 benchmarks/ct_blur/plot_blur3d.py benchmarks/ct_blur/results/confuciusornis_blur3d_runtime.csv /tmp/confuciusornis_blur3d_runtime_by_voxels.svg --x-field total_voxels --dataset-label confuciusornis
```
