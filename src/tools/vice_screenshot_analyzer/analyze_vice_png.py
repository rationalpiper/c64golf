#!/usr/bin/env python3
"""Analyze VICE PNG screenshots for AFLI/raster diagnostics.

The analyzer intentionally works from captured pixels only. It scans each PNG
from top-left to bottom-right and records exact RGB runs, then derives concrete
summaries that are useful when comparing VICE output with C64U hardware notes.
"""

from __future__ import annotations

import argparse
import json
import math
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable

from PIL import Image


Rgb = tuple[int, int, int]


@dataclass(frozen=True)
class Run:
    y: int
    x0: int
    x1: int
    color: Rgb

    @property
    def length(self) -> int:
        return self.x1 - self.x0 + 1


def color_hex(color: Rgb) -> str:
    return "#{:02X}{:02X}{:02X}".format(*color)


def parse_color(value: str) -> Rgb:
    text = value.strip()
    if text.startswith("#"):
        text = text[1:]
    if len(text) != 6:
        raise argparse.ArgumentTypeError(f"expected RRGGBB color, got {value!r}")
    try:
        return (int(text[0:2], 16), int(text[2:4], 16), int(text[4:6], 16))
    except ValueError as exc:
        raise argparse.ArgumentTypeError(f"expected RRGGBB color, got {value!r}") from exc


def load_pixels(path: Path) -> tuple[int, int, list[Rgb]]:
    image = Image.open(path).convert("RGB")
    width, height = image.size
    # Pillow exposes flattened pixels in top-left to bottom-right order.
    if hasattr(image, "get_flattened_data"):
        pixels = list(image.get_flattened_data())
    else:
        pixels = list(image.getdata())
    return width, height, pixels


def build_row_runs(width: int, height: int, pixels: list[Rgb]) -> list[Run]:
    runs: list[Run] = []
    for y in range(height):
        row_start = y * width
        x0 = 0
        color = pixels[row_start]
        for x in range(1, width):
            next_color = pixels[row_start + x]
            if next_color != color:
                runs.append(Run(y=y, x0=x0, x1=x - 1, color=color))
                x0 = x
                color = next_color
        runs.append(Run(y=y, x0=x0, x1=width - 1, color=color))
    return runs


def palette_summary(width: int, height: int, pixels: list[Rgb]) -> list[dict]:
    counts: Counter[Rgb] = Counter(pixels)
    bboxes: dict[Rgb, list[int]] = {}
    for index, color in enumerate(pixels):
        y, x = divmod(index, width)
        if color not in bboxes:
            bboxes[color] = [x, y, x, y]
        else:
            box = bboxes[color]
            box[0] = min(box[0], x)
            box[1] = min(box[1], y)
            box[2] = max(box[2], x)
            box[3] = max(box[3], y)
    total = width * height
    return [
        {
            "rank": rank,
            "rgb": list(color),
            "hex": color_hex(color),
            "pixels": count,
            "percent": round((count * 100.0) / total, 4),
            "bbox": bboxes[color],
        }
        for rank, (color, count) in enumerate(counts.most_common(), start=1)
    ]


def serialize_runs(runs: Iterable[Run]) -> list[dict]:
    return [
        {
            "y": run.y,
            "x0": run.x0,
            "x1": run.x1,
            "length": run.length,
            "rgb": list(run.color),
            "hex": color_hex(run.color),
        }
        for run in runs
    ]


def row_run_summary(runs: list[Run], all_runs: bool, max_rows: int) -> dict:
    rows: dict[int, list[Run]] = defaultdict(list)
    for run in runs:
        rows[run.y].append(run)

    if all_runs:
        selected_rows = sorted(rows)
    else:
        selected_rows = sorted(rows)[:max_rows]

    return {
        "scan_order": "top-left to bottom-right",
        "rows_reported": "all" if all_runs else len(selected_rows),
        "total_runs": len(runs),
        "runs_per_row_min": min(len(value) for value in rows.values()),
        "runs_per_row_max": max(len(value) for value in rows.values()),
        "runs_per_row_avg": round(sum(len(value) for value in rows.values()) / len(rows), 3),
        "rows": [
            {
                "y": y,
                "run_count": len(rows[y]),
                "runs": serialize_runs(rows[y]),
            }
            for y in selected_rows
        ],
    }


def find_solid_regions(
    width: int,
    height: int,
    pixels: list[Rgb],
    min_area: int,
    min_width: int,
    min_height: int,
    max_regions: int,
) -> list[dict]:
    visited = bytearray(width * height)
    regions: list[dict] = []

    for start in range(width * height):
        if visited[start]:
            continue
        color = pixels[start]
        visited[start] = 1
        queue: deque[int] = deque([start])
        count = 0
        min_x = width
        min_y = height
        max_x = 0
        max_y = 0

        while queue:
            index = queue.popleft()
            y, x = divmod(index, width)
            count += 1
            min_x = min(min_x, x)
            min_y = min(min_y, y)
            max_x = max(max_x, x)
            max_y = max(max_y, y)

            if x > 0:
                nxt = index - 1
                if not visited[nxt] and pixels[nxt] == color:
                    visited[nxt] = 1
                    queue.append(nxt)
            if x + 1 < width:
                nxt = index + 1
                if not visited[nxt] and pixels[nxt] == color:
                    visited[nxt] = 1
                    queue.append(nxt)
            if y > 0:
                nxt = index - width
                if not visited[nxt] and pixels[nxt] == color:
                    visited[nxt] = 1
                    queue.append(nxt)
            if y + 1 < height:
                nxt = index + width
                if not visited[nxt] and pixels[nxt] == color:
                    visited[nxt] = 1
                    queue.append(nxt)

        region_width = max_x - min_x + 1
        region_height = max_y - min_y + 1
        if count >= min_area and region_width >= min_width and region_height >= min_height:
            regions.append(
                {
                    "rgb": list(color),
                    "hex": color_hex(color),
                    "bbox": [min_x, min_y, max_x, max_y],
                    "width": region_width,
                    "height": region_height,
                    "pixels": count,
                    "fill_percent_of_bbox": round((count * 100.0) / (region_width * region_height), 3),
                }
            )

    regions.sort(key=lambda item: item["pixels"], reverse=True)
    return regions[:max_regions]


def group_segments(segments: list[dict], axis: str, tolerance: int) -> list[dict]:
    if axis == "h":
        key_names = ("y", "x0", "x1")
        group_coord = "rows"
    else:
        key_names = ("x", "y0", "y1")
        group_coord = "columns"

    segments.sort(key=lambda item: (item["hex"], item[key_names[1]], item[key_names[2]], item[key_names[0]]))
    groups: list[dict] = []
    for seg in segments:
        placed = False
        for group in groups:
            if seg["hex"] != group["hex"]:
                continue
            if abs(seg[key_names[1]] - group[key_names[1]]) > tolerance:
                continue
            if abs(seg[key_names[2]] - group[key_names[2]]) > tolerance:
                continue
            if seg[key_names[0]] == group["_last"] + 1:
                group[group_coord][1] = seg[key_names[0]]
                group[key_names[1]] = min(group[key_names[1]], seg[key_names[1]])
                group[key_names[2]] = max(group[key_names[2]], seg[key_names[2]])
                group["_last"] = seg[key_names[0]]
                group["segments"] += 1
                placed = True
                break
        if not placed:
            groups.append(
                {
                    "rgb": seg["rgb"],
                    "hex": seg["hex"],
                    group_coord: [seg[key_names[0]], seg[key_names[0]]],
                    key_names[1]: seg[key_names[1]],
                    key_names[2]: seg[key_names[2]],
                    "_last": seg[key_names[0]],
                    "segments": 1,
                }
            )
    for group in groups:
        del group["_last"]
        if axis == "h":
            group["height"] = group["rows"][1] - group["rows"][0] + 1
            group["width"] = group["x1"] - group["x0"] + 1
        else:
            group["width"] = group["columns"][1] - group["columns"][0] + 1
            group["height"] = group["y1"] - group["y0"] + 1
    groups.sort(key=lambda item: (item["width"] * item["height"]), reverse=True)
    return groups


def find_horizontal_bars(width: int, height: int, runs: list[Run], min_width_frac: float, tolerance: int) -> list[dict]:
    min_width = max(1, math.ceil(width * min_width_frac))
    segments = [
        {
            "y": run.y,
            "x0": run.x0,
            "x1": run.x1,
            "rgb": list(run.color),
            "hex": color_hex(run.color),
        }
        for run in runs
        if run.length >= min_width
    ]
    return group_segments(segments, axis="h", tolerance=tolerance)


def find_vertical_bars(width: int, height: int, pixels: list[Rgb], min_height_frac: float, tolerance: int) -> list[dict]:
    min_height = max(1, math.ceil(height * min_height_frac))
    segments: list[dict] = []
    for x in range(width):
        y0 = 0
        color = pixels[x]
        for y in range(1, height):
            next_color = pixels[y * width + x]
            if next_color != color:
                if y - y0 >= min_height:
                    segments.append(
                        {
                            "x": x,
                            "y0": y0,
                            "y1": y - 1,
                            "rgb": list(color),
                            "hex": color_hex(color),
                        }
                    )
                y0 = y
                color = next_color
        if height - y0 >= min_height:
            segments.append(
                {
                    "x": x,
                    "y0": y0,
                    "y1": height - 1,
                    "rgb": list(color),
                    "hex": color_hex(color),
                }
            )
    return group_segments(segments, axis="v", tolerance=tolerance)


def shifted_bands(width: int, height: int, pixels: list[Rgb], max_shift: int, min_match: float) -> list[dict]:
    observations: list[dict] = []
    for y in range(1, height):
        previous = pixels[(y - 1) * width : y * width]
        current = pixels[y * width : (y + 1) * width]
        baseline = sum(1 for x in range(width) if previous[x] == current[x]) / width
        best_shift = 0
        best_match = baseline
        for shift in range(-max_shift, max_shift + 1):
            if shift == 0:
                continue
            matches = 0
            total = 0
            for x in range(width):
                prev_x = x - shift
                if 0 <= prev_x < width:
                    total += 1
                    if previous[prev_x] == current[x]:
                        matches += 1
            if total:
                score = matches / total
                if score > best_match:
                    best_match = score
                    best_shift = shift
        if best_shift and best_match >= min_match and best_match - baseline >= 0.05:
            observations.append(
                {
                    "y": y,
                    "relative_to_y": y - 1,
                    "shift_pixels": best_shift,
                    "match_percent": round(best_match * 100.0, 3),
                    "unshifted_match_percent": round(baseline * 100.0, 3),
                }
            )

    groups: list[dict] = []
    for obs in observations:
        if groups and obs["y"] == groups[-1]["rows"][1] + 1 and obs["shift_pixels"] == groups[-1]["shift_pixels"]:
            groups[-1]["rows"][1] = obs["y"]
            groups[-1]["max_match_percent"] = max(groups[-1]["max_match_percent"], obs["match_percent"])
            groups[-1]["min_unshifted_match_percent"] = min(
                groups[-1]["min_unshifted_match_percent"], obs["unshifted_match_percent"]
            )
        else:
            groups.append(
                {
                    "rows": [obs["y"], obs["y"]],
                    "shift_pixels": obs["shift_pixels"],
                    "max_match_percent": obs["match_percent"],
                    "min_unshifted_match_percent": obs["unshifted_match_percent"],
                }
            )
    return groups


def diff_images(
    before_path: Path,
    after_path: Path,
    component_min_area: int,
    max_regions: int,
) -> dict:
    before_w, before_h, before_pixels = load_pixels(before_path)
    after_w, after_h, after_pixels = load_pixels(after_path)
    width = min(before_w, after_w)
    height = min(before_h, after_h)
    diff_mask = [False] * (width * height)
    transitions: Counter[tuple[Rgb, Rgb]] = Counter()
    diff_count = 0
    bbox: list[int] | None = None

    for y in range(height):
        for x in range(width):
            before = before_pixels[y * before_w + x]
            after = after_pixels[y * after_w + x]
            if before != after:
                diff_mask[y * width + x] = True
                transitions[(before, after)] += 1
                diff_count += 1
                if bbox is None:
                    bbox = [x, y, x, y]
                else:
                    bbox[0] = min(bbox[0], x)
                    bbox[1] = min(bbox[1], y)
                    bbox[2] = max(bbox[2], x)
                    bbox[3] = max(bbox[3], y)

    regions = diff_components(width, height, diff_mask, component_min_area, max_regions)
    return {
        "before": str(before_path),
        "after": str(after_path),
        "before_size": [before_w, before_h],
        "after_size": [after_w, after_h],
        "compared_size": [width, height],
        "different_pixels": diff_count,
        "different_percent": round((diff_count * 100.0) / (width * height), 4) if width and height else 0.0,
        "diff_bbox": bbox,
        "top_color_transitions": [
            {
                "before_rgb": list(before),
                "before_hex": color_hex(before),
                "after_rgb": list(after),
                "after_hex": color_hex(after),
                "pixels": count,
            }
            for (before, after), count in transitions.most_common(20)
        ],
        "diff_regions": regions,
    }


def diff_components(width: int, height: int, mask: list[bool], min_area: int, max_regions: int) -> list[dict]:
    visited = bytearray(width * height)
    regions: list[dict] = []
    for start, active in enumerate(mask):
        if not active or visited[start]:
            continue
        visited[start] = 1
        queue: deque[int] = deque([start])
        count = 0
        min_x = width
        min_y = height
        max_x = 0
        max_y = 0
        while queue:
            index = queue.popleft()
            y, x = divmod(index, width)
            count += 1
            min_x = min(min_x, x)
            min_y = min(min_y, y)
            max_x = max(max_x, x)
            max_y = max(max_y, y)
            for nxt in (index - 1, index + 1, index - width, index + width):
                if nxt < 0 or nxt >= width * height or visited[nxt] or not mask[nxt]:
                    continue
                nxt_y, nxt_x = divmod(nxt, width)
                if abs(nxt_x - x) + abs(nxt_y - y) != 1:
                    continue
                visited[nxt] = 1
                queue.append(nxt)
        if count >= min_area:
            regions.append(
                {
                    "bbox": [min_x, min_y, max_x, max_y],
                    "width": max_x - min_x + 1,
                    "height": max_y - min_y + 1,
                    "pixels": count,
                }
            )
    regions.sort(key=lambda item: item["pixels"], reverse=True)
    return regions[:max_regions]


def validate_calibrated(report: dict, black: Rgb) -> dict:
    black_hex = color_hex(black)
    black_regions = [region for region in report["solid_regions"] if region["hex"] == black_hex]
    large_black_regions = [
        region
        for region in black_regions
        if region["width"] >= report["image"]["width"] * 0.35
        and region["height"] >= report["image"]["height"] * 0.12
    ]
    black_vertical_bars = [
        bar
        for bar in report["vertical_bars"]
        if bar["hex"] == black_hex and bar["height"] >= report["image"]["height"] * 0.45
    ]
    pale_vertical_bars = [
        bar
        for bar in report["vertical_bars"]
        if bar["hex"] != black_hex and bar["height"] >= report["image"]["height"] * 0.45
    ]
    pass_status = bool(large_black_regions and black_vertical_bars and pale_vertical_bars)
    return {
        "target": "afli_kernel80_d011_only_probe calibrated VICE/hardware baseline",
        "status": "PASS" if pass_status else "FAIL",
        "criteria": {
            "large_black_region_present": bool(large_black_regions),
            "black_vertical_bars_present": bool(black_vertical_bars),
            "nonblack_vertical_bars_present": bool(pale_vertical_bars),
        },
        "large_black_regions": large_black_regions[:5],
        "black_vertical_bars": black_vertical_bars[:10],
        "nonblack_vertical_bars": pale_vertical_bars[:10],
    }


def analyze_image(args: argparse.Namespace, image_path: Path) -> dict:
    width, height, pixels = load_pixels(image_path)
    runs = build_row_runs(width, height, pixels)
    solid_regions = find_solid_regions(
        width=width,
        height=height,
        pixels=pixels,
        min_area=args.min_solid_area,
        min_width=args.min_solid_width,
        min_height=args.min_solid_height,
        max_regions=args.max_regions,
    )
    report = {
        "image": {
            "path": str(image_path),
            "width": width,
            "height": height,
            "pixels": width * height,
        },
        "palette": palette_summary(width, height, pixels),
        "row_runs": row_run_summary(runs, args.all_row_runs, args.max_rows),
        "solid_regions": solid_regions,
        "horizontal_bars": find_horizontal_bars(width, height, runs, args.min_bar_frac, args.bar_tolerance)[
            : args.max_bars
        ],
        "vertical_bars": find_vertical_bars(width, height, pixels, args.min_vertical_frac, args.bar_tolerance)[
            : args.max_bars
        ],
        "likely_shifted_bands": shifted_bands(width, height, pixels, args.max_shift, args.min_shift_match),
    }
    if args.validate_calibrated:
        report["calibrated_validation"] = validate_calibrated(report, args.black)
    return report


def print_text_summary(report: dict) -> None:
    image = report["image"]
    print(f"{image['path']}")
    print(f"  size: {image['width']}x{image['height']} ({image['pixels']} pixels)")
    print("  palette:")
    for entry in report["palette"][:16]:
        print(
            f"    {entry['rank']:>2}. {entry['hex']} rgb={entry['rgb']} "
            f"pixels={entry['pixels']} ({entry['percent']}%) bbox={entry['bbox']}"
        )
    if len(report["palette"]) > 16:
        print(f"    ... {len(report['palette']) - 16} more colors")

    print("  large solid regions:")
    for region in report["solid_regions"][:10]:
        print(
            f"    {region['hex']} bbox={region['bbox']} size={region['width']}x{region['height']} "
            f"pixels={region['pixels']} fill={region['fill_percent_of_bbox']}%"
        )

    print("  horizontal bars:")
    for bar in report["horizontal_bars"][:10]:
        print(f"    {bar['hex']} rows={bar['rows']} x={bar['x0']}..{bar['x1']} size={bar['width']}x{bar['height']}")

    print("  vertical bars:")
    for bar in report["vertical_bars"][:10]:
        print(f"    {bar['hex']} cols={bar['columns']} y={bar['y0']}..{bar['y1']} size={bar['width']}x{bar['height']}")

    if report["likely_shifted_bands"]:
        print("  likely shifted bands:")
        for band in report["likely_shifted_bands"][:10]:
            print(
                f"    rows={band['rows']} shift={band['shift_pixels']}px "
                f"match={band['max_match_percent']}% unshifted_min={band['min_unshifted_match_percent']}%"
            )
    else:
        print("  likely shifted bands: none")

    validation = report.get("calibrated_validation")
    if validation:
        print(f"  calibrated validation: {validation['status']} {validation['criteria']}")


def main() -> int:
    parser = argparse.ArgumentParser(description="Analyze VICE PNG screenshots using exact RGB pixel data.")
    parser.add_argument("images", nargs="+", type=Path, help="PNG screenshot(s) to analyze")
    parser.add_argument("--diff", nargs=2, metavar=("BEFORE", "AFTER"), type=Path, help="also compare two screenshots")
    parser.add_argument("--json-out", type=Path, help="write full report JSON to this path")
    parser.add_argument("--all-row-runs", action="store_true", help="include row runs for every row in JSON")
    parser.add_argument("--max-rows", type=int, default=12, help="row count to include when --all-row-runs is not set")
    parser.add_argument("--min-solid-area", type=int, default=128, help="minimum connected solid region area")
    parser.add_argument("--min-solid-width", type=int, default=4, help="minimum connected solid region width")
    parser.add_argument("--min-solid-height", type=int, default=4, help="minimum connected solid region height")
    parser.add_argument("--max-regions", type=int, default=30, help="maximum solid/diff regions to report")
    parser.add_argument("--min-bar-frac", type=float, default=0.45, help="minimum horizontal run width as image fraction")
    parser.add_argument("--min-vertical-frac", type=float, default=0.45, help="minimum vertical run height as image fraction")
    parser.add_argument("--bar-tolerance", type=int, default=2, help="pixel tolerance when grouping bars")
    parser.add_argument("--max-bars", type=int, default=40, help="maximum horizontal/vertical bars to report")
    parser.add_argument("--max-shift", type=int, default=16, help="maximum adjacent-row shift to test")
    parser.add_argument("--min-shift-match", type=float, default=0.65, help="minimum shifted-row match ratio")
    parser.add_argument("--validate-calibrated", action="store_true", help="check calibrated D011-only baseline traits")
    parser.add_argument("--black", type=parse_color, default=(0, 0, 0), help="black RGB used by calibrated validation")
    args = parser.parse_args()

    reports = [analyze_image(args, image_path) for image_path in args.images]
    result: dict = {"reports": reports}
    if args.diff:
        result["diff"] = diff_images(args.diff[0], args.diff[1], args.min_solid_area, args.max_regions)

    if args.json_out:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(json.dumps(result, indent=2), encoding="utf-8")

    for report in reports:
        print_text_summary(report)
    if "diff" in result:
        diff = result["diff"]
        print("diff:")
        print(f"  before: {diff['before']}")
        print(f"  after:  {diff['after']}")
        print(f"  compared size: {diff['compared_size']}")
        print(f"  different pixels: {diff['different_pixels']} ({diff['different_percent']}%)")
        print(f"  diff bbox: {diff['diff_bbox']}")
        for transition in diff["top_color_transitions"][:10]:
            print(
                f"    {transition['before_hex']} -> {transition['after_hex']}: "
                f"{transition['pixels']} pixels"
            )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
