# CT Blur Benchmark Usage

This folder benchmarks the real `Scans/TestVolume` fixture rather than a synthetic volume.

The benchmark loads the full `32x32x32` scan stack and extracts centered cubic crops with
increasing edge lengths, so both filters are measured on the same anatomy at multiple scales.

## Files

- `blur3d_benchmark.cpp`: runs Gaussian and median 3D blur timings and writes a CSV file
- `run_blur3d_benchmark.sh`: compiles the benchmark and generates fresh results
- `plot_blur3d.py`: turns the CSV into SVG log-log plots without third-party Python packages

## Typical usage

```bash
bash benchmarks/ct_blur/run_blur3d_benchmark.sh
```

That generates:

- `benchmarks/ct_blur/results/blur3d_runtime.csv`
- `benchmarks/ct_blur/results/blur3d_runtime_by_edge.svg`
- `benchmarks/ct_blur/results/blur3d_runtime_by_voxels.svg`

To override the measured cube sizes or repetition count:

```bash
bash benchmarks/ct_blur/run_blur3d_benchmark.sh --sizes 8,12,16,20,24,28,32 --repeats 5
```

If you want to regenerate only one plot style manually:

```bash
python3 benchmarks/ct_blur/plot_blur3d.py benchmarks/ct_blur/results/blur3d_runtime.csv /tmp/blur3d_runtime_by_voxels.svg --x-field total_voxels
```
