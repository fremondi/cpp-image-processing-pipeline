# CT Blur Benchmark

This folder benchmarks the real `Scans/TestVolume` fixture rather than a synthetic volume.

The benchmark loads the full `32x32x32` scan stack and extracts centered cubic crops with
increasing edge lengths, so both filters are measured on the same anatomy at multiple scales.

## Files

- `blur3d_benchmark.cpp`: runs Gaussian and median 3D blur timings and writes a CSV file
- `run_blur3d_benchmark.sh`: compiles the benchmark and generates fresh results
- `plot_blur3d.py`: turns the CSV into an SVG log-log plot without third-party Python packages

## Typical usage

```bash
bash benchmarks/ct_blur/run_blur3d_benchmark.sh
```

To override the measured cube sizes or repetition count:

```bash
bash benchmarks/ct_blur/run_blur3d_benchmark.sh --sizes 8,12,16,20,24,28,32 --repeats 5
```
