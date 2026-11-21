#!/usr/bin/env python3
"""Compare same-state raw RGBA title frames from the recomp probe and native slice."""
import argparse
import json
from pathlib import Path


def load(path, width, height):
    data = Path(path).read_bytes()
    expected = width * height * 4
    if len(data) != expected:
        raise ValueError(f"{path}: expected {expected} RGBA bytes, got {len(data)}")
    return data


def compare(reference, candidate, width, height):
    count = width * height
    groups = {"exact": 0, "delta_1_2": 0, "delta_3_8": 0,
              "delta_9_32": 0, "delta_33_127": 0, "delta_128_255": 0}
    rgb_diff = alpha_only = zero_disagree = max_rgb = 0
    rgb_abs = [0, 0, 0]
    regions = {"upper": 0, "lower": 0}
    for pixel in range(count):
        at = pixel * 4
        diffs = [abs(reference[at + k] - candidate[at + k]) for k in range(3)]
        delta = max(diffs)
        for k in range(3):
            rgb_abs[k] += diffs[k]
        max_rgb = max(max_rgb, delta)
        if delta:
            rgb_diff += 1
            regions["upper" if pixel // width < height * 3 // 4 else "lower"] += 1
        elif reference[at + 3] != candidate[at + 3]:
            alpha_only += 1
        zero_disagree += (reference[at:at + 3] == b"\0\0\0") != (candidate[at:at + 3] == b"\0\0\0")
        group = ("exact" if delta == 0 else "delta_1_2" if delta <= 2 else
                 "delta_3_8" if delta <= 8 else "delta_9_32" if delta <= 32 else
                 "delta_33_127" if delta <= 127 else "delta_128_255")
        groups[group] += 1
    return {"pixels": count, "rgb_different": rgb_diff, "alpha_only": alpha_only,
            "rgb_zero_disagree": zero_disagree, "max_rgb_delta": max_rgb,
            "mean_abs_rgb": [round(v / count, 3) for v in rgb_abs],
            "rgb_delta_buckets": groups, "rgb_different_by_region": regions}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", help="recomp raw RGBA at the aligned flip")
    parser.add_argument("cpu", help="native CPU raw RGBA at the aligned frame")
    parser.add_argument("hal", help="native HAL raw RGBA at the aligned frame")
    parser.add_argument("--width", type=int, default=640)
    parser.add_argument("--height", type=int, default=448)
    args = parser.parse_args()
    if args.width <= 0 or args.height <= 0:
        parser.error("width and height must be positive")
    reference = load(args.reference, args.width, args.height)
    cpu = load(args.cpu, args.width, args.height)
    hal = load(args.hal, args.width, args.height)
    result = {"reference": args.reference, "cpu": args.cpu, "hal": args.hal,
              "recomp_vs_cpu": compare(reference, cpu, args.width, args.height),
              "recomp_vs_hal": compare(reference, hal, args.width, args.height),
              "cpu_vs_hal": compare(cpu, hal, args.width, args.height)}
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
