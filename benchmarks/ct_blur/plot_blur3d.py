#!/usr/bin/env python3

import csv
import math
import pathlib
import sys


WIDTH = 960
HEIGHT = 640
MARGIN_LEFT = 100
MARGIN_RIGHT = 40
MARGIN_TOP = 50
MARGIN_BOTTOM = 90

X_AXIS_OPTIONS = {
    "edge_length": {
        "title": "3D Blur Runtime Scaling",
        "label": "Cube edge length from CT scan (log scale)",
    },
    "total_voxels": {
        "title": "3D Blur Runtime Scaling by CT Cube Volume",
        "label": "Total voxels in centered CT crop (log scale)",
    },
}

def read_rows(path: pathlib.Path):
    with path.open(newline="", encoding="utf-8") as handle:
        reader = csv.DictReader(handle)
        rows = []

        for row in reader:
            rows.append(
                {
                    "edge_length": float(row["edge_length"]),
                    "total_voxels": float(row["total_voxels"]),
                    "gaussian_seconds": float(row["gaussian_seconds"]),
                    "median_seconds": float(row["median_seconds"]),
                }
            )

    if not rows:
        raise ValueError("CSV contained no data rows.")

    return rows


def svg_escape(text: str) -> str:
    return (
        text.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
        .replace('"', "&quot;")
    )


def scale_log(value: float, low: float, high: float, span: float) -> float:
    return (math.log10(value) - math.log10(low)) / (math.log10(high) - math.log10(low)) * span


def padded_log_bounds(low: float, high: float, padding_ratio: float):
    log_low = math.log10(low)
    log_high = math.log10(high)
    span = log_high - log_low

    if span <= 0.0:
        span = 1.0

    return 10 ** (log_low - span * padding_ratio), 10 ** (log_high + span * padding_ratio)


def snap_log_bounds(low: float, high: float):
    return 10 ** math.floor(math.log10(low)), 10 ** math.ceil(math.log10(high))


def build_ticks(low: float, high: float):
    start_power = math.floor(math.log10(low))
    end_power = math.ceil(math.log10(high))
    major_ticks = []
    minor_ticks = []

    for power in range(start_power, end_power + 1):
        base = 10 ** power
        for multiplier in range(1, 10):
            value = multiplier * base
            if low <= value <= high:
                if multiplier == 1:
                    major_ticks.append(value)
                else:
                    minor_ticks.append(value)

    return sorted(set(major_ticks)), sorted(set(minor_ticks))


def build_x_ticks(rows, x_field: str, low: float, high: float):
    if x_field == "edge_length":
        measured_values = sorted({row[x_field] for row in rows})
        return measured_values, []

    return build_ticks(low, high)


def format_scientific(value: float) -> str:
    exponent = int(math.floor(math.log10(value)))
    mantissa = value / (10 ** exponent)
    rounded = round(mantissa)

    if abs(mantissa - rounded) < 1e-9:
        mantissa_text = str(int(rounded))
    else:
        mantissa_text = f"{mantissa:.1f}".rstrip("0").rstrip(".")

    return f"{mantissa_text}e{exponent}"


def format_tick(value: float, axis: str, x_field: str) -> str:
    if axis == "y":
        return format_scientific(value)

    if x_field == "total_voxels":
        return format_scientific(value)

    if x_field == "edge_length":
        if value >= 10:
            return format_scientific(value)
        return str(int(value)) if value.is_integer() else f"{value:g}"

    return str(int(value)) if value.is_integer() else f"{value:g}"


def regression_slope(rows, x_field: str, y_field: str) -> float:
    log_x = [math.log10(row[x_field]) for row in rows]
    log_y = [math.log10(row[y_field]) for row in rows]
    mean_x = sum(log_x) / len(log_x)
    mean_y = sum(log_y) / len(log_y)

    numerator = sum((x - mean_x) * (y - mean_y) for x, y in zip(log_x, log_y))
    denominator = sum((x - mean_x) ** 2 for x in log_x)
    return numerator / denominator


def points(rows, x_field, y_field, x_min, x_max, y_min, y_max):
    plot_width = WIDTH - MARGIN_LEFT - MARGIN_RIGHT
    plot_height = HEIGHT - MARGIN_TOP - MARGIN_BOTTOM
    result = []

    for row in rows:
        x = MARGIN_LEFT + scale_log(row[x_field], x_min, x_max, plot_width)
        y = HEIGHT - MARGIN_BOTTOM - scale_log(row[y_field], y_min, y_max, plot_height)
        result.append((x, y, row))

    return result


def polyline(point_rows, color: str, dashed: bool = False):
    pairs = " ".join(f"{x:.2f},{y:.2f}" for x, y, _ in point_rows)
    dash_attr = ' stroke-dasharray="8 6"' if dashed else ""
    return (
        f'<polyline fill="none" stroke="{color}" stroke-width="3"{dash_attr} '
        f'stroke-linejoin="round" stroke-linecap="round" points="{pairs}" />'
    )


def circles(point_rows, color: str, label: str, field: str, hollow: bool = False):
    items = []

    for x, y, row in point_rows:
        qualifier = "extrapolated, " if row.get("extrapolated") else ""
        tooltip = (
            f"{label}: {qualifier}edge={int(row['edge_length'])}, voxels={int(row['total_voxels'])}, "
            f"time={row[field]:.6f}s"
        )
        fill = "#fffdf8" if hollow else color
        stroke = color
        items.append(
            f'<circle cx="{x:.2f}" cy="{y:.2f}" r="5" fill="{fill}" stroke="{stroke}" stroke-width="2">'
            f"<title>{svg_escape(tooltip)}</title></circle>"
        )

    return "\n".join(items)


def main():
    if len(sys.argv) not in (3, 5, 7):
        print(
            "Usage: plot_blur3d.py input.csv output.svg [--x-field edge_length|total_voxels] "
            "[--dataset-label label]",
            file=sys.stderr,
        )
        sys.exit(1)

    input_path = pathlib.Path(sys.argv[1])
    output_path = pathlib.Path(sys.argv[2])
    x_field = "edge_length"
    dataset_label = ""

    extra_args = sys.argv[3:]
    for index in range(0, len(extra_args), 2):
        flag = extra_args[index]
        if index + 1 >= len(extra_args):
            print(f"Missing value for {flag}", file=sys.stderr)
            sys.exit(1)

        value = extra_args[index + 1]
        if flag == "--x-field":
            x_field = value
        elif flag == "--dataset-label":
            dataset_label = value
        else:
            print(f"Unknown option: {flag}", file=sys.stderr)
            sys.exit(1)

    if x_field not in X_AXIS_OPTIONS:
        print(f"Unsupported x-axis field: {x_field}", file=sys.stderr)
        sys.exit(1)

    measured_rows = read_rows(input_path)
    rows = measured_rows

    # The CSV stores both geometric size and total voxel count, which lets us
    # redraw the same benchmark data with different x-axis interpretations.
    raw_x_min = min(row[x_field] for row in rows)
    raw_x_max = max(row[x_field] for row in rows)
    raw_y_min = min(min(row["gaussian_seconds"], row["median_seconds"]) for row in rows)
    raw_y_max = max(max(row["gaussian_seconds"], row["median_seconds"]) for row in rows)
    # Keep the edge plot tightly padded around the measured range so the points
    # sit centered, while preserving logarithmic spacing between powers of two.
    if x_field == "edge_length":
        x_min, x_max = padded_log_bounds(raw_x_min, raw_x_max, 0.18)
    else:
        x_min, x_max = padded_log_bounds(raw_x_min, raw_x_max, 0.08)
    y_min, y_max = snap_log_bounds(raw_y_min, raw_y_max)

    x_major_ticks, x_minor_ticks = build_x_ticks(rows, x_field, x_min, x_max)
    y_major_ticks, y_minor_ticks = build_ticks(y_min, y_max)
    gaussian_measured_points = points(measured_rows, x_field, "gaussian_seconds", x_min, x_max, y_min, y_max)
    median_measured_points = points(measured_rows, x_field, "median_seconds", x_min, x_max, y_min, y_max)
    gaussian_slope = regression_slope(measured_rows, x_field, "gaussian_seconds")
    median_slope = regression_slope(measured_rows, x_field, "median_seconds")

    plot_width = WIDTH - MARGIN_LEFT - MARGIN_RIGHT
    plot_height = HEIGHT - MARGIN_TOP - MARGIN_BOTTOM
    bottom = HEIGHT - MARGIN_BOTTOM
    right = WIDTH - MARGIN_RIGHT

    output_path.parent.mkdir(parents=True, exist_ok=True)

    with output_path.open("w", encoding="utf-8") as handle:
        title = X_AXIS_OPTIONS[x_field]["title"]
        if dataset_label:
            title += f" for {dataset_label}"

        handle.write(
            f"""<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" height="{HEIGHT}" viewBox="0 0 {WIDTH} {HEIGHT}">
<rect width="100%" height="100%" fill="#fffaf3" />
<rect x="{MARGIN_LEFT}" y="{MARGIN_TOP}" width="{plot_width}" height="{plot_height}" fill="#fffdf8" stroke="#d8ccb8" />
<text x="{WIDTH / 2:.1f}" y="28" text-anchor="middle" font-size="24" font-family="sans-serif" fill="#2f2419">{title}</text>
<text x="{WIDTH / 2:.1f}" y="{HEIGHT - 24}" text-anchor="middle" font-size="18" font-family="sans-serif" fill="#2f2419">{X_AXIS_OPTIONS[x_field]["label"]}</text>
<text x="26" y="{HEIGHT / 2:.1f}" text-anchor="middle" font-size="18" font-family="sans-serif" fill="#2f2419" transform="rotate(-90 26 {HEIGHT / 2:.1f})">Time in seconds (log scale)</text>
"""
        )

        for tick in x_minor_ticks:
            x = MARGIN_LEFT + scale_log(tick, x_min, x_max, plot_width)
            handle.write(
                f'<line x1="{x:.2f}" y1="{MARGIN_TOP}" x2="{x:.2f}" y2="{bottom}" stroke="#f3eadb" />\n'
            )
            handle.write(
                f'<line x1="{x:.2f}" y1="{bottom}" x2="{x:.2f}" y2="{bottom + 6}" stroke="#b79f82" stroke-width="1" />\n'
            )
            handle.write(
                f'<line x1="{x:.2f}" y1="{MARGIN_TOP - 6}" x2="{x:.2f}" y2="{MARGIN_TOP}" stroke="#b79f82" stroke-width="1" />\n'
            )

        for tick in x_major_ticks:
            x = MARGIN_LEFT + scale_log(tick, x_min, x_max, plot_width)
            handle.write(
                f'<line x1="{x:.2f}" y1="{MARGIN_TOP}" x2="{x:.2f}" y2="{bottom}" stroke="#e6d8c2" />\n'
            )
            handle.write(
                f'<line x1="{x:.2f}" y1="{bottom}" x2="{x:.2f}" y2="{bottom + 10}" stroke="#8b755a" stroke-width="1.5" />\n'
            )
            handle.write(
                f'<line x1="{x:.2f}" y1="{MARGIN_TOP - 10}" x2="{x:.2f}" y2="{MARGIN_TOP}" stroke="#8b755a" stroke-width="1.5" />\n'
            )
            handle.write(
                f'<text x="{x:.2f}" y="{bottom + 24}" text-anchor="middle" font-size="14" font-family="sans-serif" fill="#584b3b">{format_tick(tick, "x", x_field)}</text>\n'
            )

        for tick in y_minor_ticks:
            y = bottom - scale_log(tick, y_min, y_max, plot_height)
            handle.write(
                f'<line x1="{MARGIN_LEFT}" y1="{y:.2f}" x2="{right}" y2="{y:.2f}" stroke="#f3eadb" />\n'
            )
            handle.write(
                f'<line x1="{MARGIN_LEFT - 6}" y1="{y:.2f}" x2="{MARGIN_LEFT}" y2="{y:.2f}" stroke="#b79f82" stroke-width="1" />\n'
            )
            handle.write(
                f'<line x1="{right}" y1="{y:.2f}" x2="{right + 6}" y2="{y:.2f}" stroke="#b79f82" stroke-width="1" />\n'
            )

        for tick in y_major_ticks:
            y = bottom - scale_log(tick, y_min, y_max, plot_height)
            handle.write(
                f'<line x1="{MARGIN_LEFT}" y1="{y:.2f}" x2="{right}" y2="{y:.2f}" stroke="#e6d8c2" />\n'
            )
            handle.write(
                f'<line x1="{MARGIN_LEFT - 10}" y1="{y:.2f}" x2="{MARGIN_LEFT}" y2="{y:.2f}" stroke="#8b755a" stroke-width="1.5" />\n'
            )
            handle.write(
                f'<line x1="{right}" y1="{y:.2f}" x2="{right + 10}" y2="{y:.2f}" stroke="#8b755a" stroke-width="1.5" />\n'
            )
            handle.write(
                f'<text x="{MARGIN_LEFT - 14}" y="{y + 5:.2f}" text-anchor="end" font-size="14" font-family="sans-serif" fill="#584b3b">{format_tick(tick, "y", x_field)}</text>\n'
            )

        handle.write(
            f'<line x1="{MARGIN_LEFT}" y1="{bottom}" x2="{right}" y2="{bottom}" stroke="#7d6a55" stroke-width="2" />\n'
        )
        handle.write(
            f'<line x1="{MARGIN_LEFT}" y1="{MARGIN_TOP}" x2="{MARGIN_LEFT}" y2="{bottom}" stroke="#7d6a55" stroke-width="2" />\n'
        )
        handle.write(polyline(gaussian_measured_points, "#006d77") + "\n")
        handle.write(polyline(median_measured_points, "#c04b32") + "\n")
        handle.write(circles(gaussian_measured_points, "#006d77", "Gaussian 3D blur", "gaussian_seconds") + "\n")
        handle.write(circles(median_measured_points, "#c04b32", "Median 3D blur", "median_seconds") + "\n")
        handle.write(
            f'<rect x="{WIDTH - 292}" y="58" width="242" height="90" rx="10" fill="#fffdf8" stroke="#d8ccb8" />\n'
        )
        handle.write(
            f'<line x1="{WIDTH - 274}" y1="82" x2="{WIDTH - 224}" y2="82" stroke="#006d77" stroke-width="3" />\n'
        )
        handle.write(
            f'<circle cx="{WIDTH - 249}" cy="82" r="5" fill="#006d77" />\n'
        )
        handle.write(
            f'<text x="{WIDTH - 212}" y="87" font-size="16" font-family="sans-serif" fill="#2f2419">Gaussian 3D blur</text>\n'
        )
        handle.write(
            f'<text x="{WIDTH - 212}" y="106" font-size="13" font-family="sans-serif" fill="#6c5b4a">gradient ~= {gaussian_slope:.2f}</text>\n'
        )
        handle.write(
            f'<line x1="{WIDTH - 274}" y1="122" x2="{WIDTH - 224}" y2="122" stroke="#c04b32" stroke-width="3" />\n'
        )
        handle.write(
            f'<circle cx="{WIDTH - 249}" cy="122" r="5" fill="#c04b32" />\n'
        )
        handle.write(
            f'<text x="{WIDTH - 212}" y="127" font-size="16" font-family="sans-serif" fill="#2f2419">Median 3D blur</text>\n'
        )
        handle.write(
            f'<text x="{WIDTH - 212}" y="146" font-size="13" font-family="sans-serif" fill="#6c5b4a">gradient ~= {median_slope:.2f}</text>\n'
        )
        handle.write("</svg>\n")


if __name__ == "__main__":
    main()
