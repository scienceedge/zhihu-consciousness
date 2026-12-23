#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
量子颜色分类器 / Quantum Color Classifier

这是一个不依赖第三方量子框架的三量子比特状态向量模拟器。
This is a dependency-free three-qubit state-vector simulator.

它不是真实量子硬件结果；所有振幅、门操作、纠缠、保真度和测量概率都在 CPU 上按复数向量计算。
It does not use real quantum hardware; amplitudes, gates, entanglement, fidelity and probabilities are computed classically.
"""

from __future__ import annotations

import argparse
import colorsys
import json
import math
import sys
from dataclasses import dataclass
from typing import Dict, List, Optional, Sequence, Tuple

RGB = Tuple[int, int, int]
State = List[complex]

QUBIT_COUNT = 3
DIM = 1 << QUBIT_COUNT
RGB_CHANNEL_LEVELS = 256
MEASURABLE_RGB_COLORS = RGB_CHANNEL_LEVELS ** 3

# 判定参数。它们是工程阈值，不是量子力学常数。
# Decision thresholds. They are engineering settings, not constants from quantum mechanics.
KNOWN_CONFIDENCE_THRESHOLD = 0.55
SMALL_MARGIN = 0.08
TINY_MARGIN = 0.04
HIGH_ENTROPY = 0.86
QUANTUM_TEMPERATURE = 120.0
CLASSICAL_BANDWIDTH = 0.05
RGB_CHANNEL_BITS = 8
RGB_CHANNEL_LEVELS = 1 << RGB_CHANNEL_BITS
RGB_CHANNEL_MAX = RGB_CHANNEL_LEVELS - 1
MEASURABLE_RGB_COLORS = RGB_CHANNEL_LEVELS ** 3
SUPPORTED_CHANNEL_BITS = (8, 16)
COLOR_SPACE_TOTALS = {bits: (1 << bits) ** 3 for bits in SUPPORTED_CHANNEL_BITS}


@dataclass(frozen=True)
class ColorPrototype:
    zh: str
    en: str
    rgb: RGB


PROTOTYPES: List[ColorPrototype] = [
    ColorPrototype("红色", "red", (214, 39, 40)),
    ColorPrototype("橙色", "orange", (245, 130, 32)),
    ColorPrototype("黄色", "yellow", (240, 214, 48)),
    ColorPrototype("绿色", "green", (44, 160, 44)),
    ColorPrototype("青色", "cyan", (38, 190, 205)),
    ColorPrototype("蓝色", "blue", (38, 88, 210)),
    ColorPrototype("紫色", "purple", (132, 70, 196)),
    ColorPrototype("粉色", "pink", (238, 132, 178)),
    ColorPrototype("黑色", "black", (24, 24, 28)),
    ColorPrototype("白色", "white", (238, 238, 232)),
    ColorPrototype("灰色", "gray", (128, 128, 132)),
    ColorPrototype("深红色", "dark red", (139, 22, 34)),
    ColorPrototype("酒红色", "wine red", (114, 24, 48)),
    ColorPrototype("砖红色", "brick red", (178, 74, 58)),
    ColorPrototype("珊瑚橙", "coral", (255, 127, 80)),
    ColorPrototype("橙红色", "orange red", (255, 83, 0)),
    ColorPrototype("琥珀色", "amber", (255, 179, 0)),
    ColorPrototype("金色", "gold", (214, 175, 55)),
    ColorPrototype("米色", "beige", (228, 216, 189)),
    ColorPrototype("棕色", "brown", (150, 91, 44)),
    ColorPrototype("咖啡色", "coffee brown", (91, 58, 41)),
    ColorPrototype("卡其色", "khaki", (195, 176, 120)),
    ColorPrototype("橄榄绿", "olive green", (107, 142, 35)),
    ColorPrototype("青柠绿", "lime green", (158, 204, 34)),
    ColorPrototype("墨绿色", "dark green", (0, 105, 74)),
    ColorPrototype("青绿色", "teal", (0, 139, 139)),
    ColorPrototype("天蓝色", "sky blue", (86, 180, 233)),
    ColorPrototype("浅蓝色", "light blue", (173, 216, 230)),
    ColorPrototype("藏青色", "navy blue", (24, 42, 84)),
    ColorPrototype("靛蓝色", "indigo", (63, 81, 181)),
    ColorPrototype("蓝紫色", "violet", (106, 90, 205)),
    ColorPrototype("深紫色", "dark purple", (78, 32, 120)),
    ColorPrototype("洋红色", "magenta", (214, 51, 132)),
    ColorPrototype("玫瑰红", "rose red", (224, 80, 120)),
    ColorPrototype("桃粉色", "peach pink", (255, 153, 187)),
    ColorPrototype("浅粉色", "light pink", (255, 205, 220)),
    ColorPrototype("银色", "silver", (192, 192, 192)),
    ColorPrototype("炭灰色", "charcoal", (54, 54, 60)),
    ColorPrototype("象牙白", "ivory", (245, 240, 225)),
    ColorPrototype("薄荷绿", "mint green", (120, 220, 180)),
]


def ry_matrix(theta: float) -> Tuple[Tuple[complex, complex], Tuple[complex, complex]]:
    """Ry 旋转门。/ Ry rotation gate."""
    c = math.cos(theta / 2.0)
    s = math.sin(theta / 2.0)
    return ((c + 0j, -s + 0j), (s + 0j, c + 0j))


def rz_matrix(phi: float) -> Tuple[Tuple[complex, complex], Tuple[complex, complex]]:
    """Rz 相位门。/ Rz phase gate."""
    return (
        (math.cos(phi / 2.0) - 1j * math.sin(phi / 2.0), 0j),
        (0j, math.cos(phi / 2.0) + 1j * math.sin(phi / 2.0)),
    )


def apply_single_qubit_gate(state: State, qubit: int, matrix: Sequence[Sequence[complex]]) -> State:
    """把 2x2 门作用到指定量子位；q0 是最高位。/ Apply a 2x2 gate to one qubit."""
    if qubit not in (0, 1, 2):
        raise ValueError("qubit must be 0, 1, or 2")

    bit = QUBIT_COUNT - 1 - qubit
    mask = 1 << bit
    result: State = [0j] * DIM

    for i in range(DIM):
        if i & mask:
            continue
        j = i | mask
        a = state[i]
        b = state[j]
        result[i] = matrix[0][0] * a + matrix[0][1] * b
        result[j] = matrix[1][0] * a + matrix[1][1] * b

    return result


def apply_cnot(state: State, control: int, target: int) -> State:
    """CNOT：控制位为 1 时翻转目标位。/ CNOT flips the target when the control is 1."""
    control_bit = QUBIT_COUNT - 1 - control
    target_bit = QUBIT_COUNT - 1 - target
    control_mask = 1 << control_bit
    target_mask = 1 << target_bit
    result = state.copy()

    for i in range(DIM):
        if i & target_mask:
            continue
        if (i & control_mask) == 0:
            continue
        j = i | target_mask
        result[i], result[j] = result[j], result[i]

    return result


def channel_max_for_bits(channel_bits: int) -> int:
    if channel_bits not in SUPPORTED_CHANNEL_BITS:
        raise ValueError("channel_bits must be 8 or 16")
    return (1 << channel_bits) - 1


def normalize_rgb(rgb: RGB, channel_max: int = RGB_CHANNEL_MAX) -> Tuple[float, float, float]:
    values = []
    for value in rgb:
        if not 0 <= int(value) <= channel_max:
            raise ValueError(f"RGB channels must be between 0 and {channel_max}")
        values.append(int(value) / float(channel_max))
    return tuple(values)  # type: ignore[return-value]


def encode_color(rgb: RGB, channel_max: int = RGB_CHANNEL_MAX) -> Tuple[State, State, List[float]]:
    """
    真实编码过程：
    1. RGB 归一化到 0..1；
    2. 每个通道映射成 Ry 角度 pi*x；
    3. Rz 加入通道相位；
    4. CNOT 环产生三比特关联。

    The pre-entanglement state is also returned so the rotation encoding can be read back.
    """
    channels = normalize_rgb(rgb, channel_max)
    angles = [math.pi * x for x in channels]

    encoded: State = [1 + 0j] + [0j] * (DIM - 1)
    for qubit, theta in enumerate(angles):
        encoded = apply_single_qubit_gate(encoded, qubit, ry_matrix(theta))
        encoded = apply_single_qubit_gate(encoded, qubit, rz_matrix(theta * 0.5))

    entangled = encoded.copy()
    for control, target in ((0, 1), (1, 2), (2, 0)):
        entangled = apply_cnot(entangled, control, target)

    return entangled, encoded, angles


def qubit_one_probabilities(state: State) -> List[float]:
    """计算每个量子位测得 1 的边缘概率。/ Marginal P(1) for each qubit."""
    probabilities = []
    for qubit in range(QUBIT_COUNT):
        bit = QUBIT_COUNT - 1 - qubit
        mask = 1 << bit
        probability = sum(abs(amplitude) ** 2 for index, amplitude in enumerate(state) if index & mask)
        probabilities.append(min(1.0, max(0.0, probability)))
    return probabilities


def decode_rotation_rgb(pre_entanglement_state: State, channel_max: int = RGB_CHANNEL_MAX) -> RGB:
    """
    Ry 编码的逆映射：P(1)=sin²(theta/2)，theta=pi*x。
    Inverse map of the Ry angle encoder. Rz does not change computational-basis probabilities.
    """
    decoded = []
    for p1 in qubit_one_probabilities(pre_entanglement_state):
        x = (2.0 / math.pi) * math.asin(math.sqrt(max(0.0, min(1.0, p1))))
        decoded.append(int(round(x * channel_max)))
    return tuple(decoded)  # type: ignore[return-value]


def state_fidelity(left: State, right: State) -> float:
    """纯态保真度 |<psi|phi>|²。/ Pure-state fidelity."""
    overlap = sum(a.conjugate() * b for a, b in zip(left, right))
    return min(1.0, max(0.0, abs(overlap) ** 2))


def weighted_rgb_distance(
    left: RGB,
    right: RGB,
    left_max: int = RGB_CHANNEL_MAX,
    right_max: int = RGB_CHANNEL_MAX,
) -> float:
    """人眼通道权重下的归一化 RGB 距离。/ Weighted perceptual RGB distance in 0..1."""
    r1, g1, b1 = left
    r2, g2, b2 = right
    dr = r1 / left_max - r2 / right_max
    dg = g1 / left_max - g2 / right_max
    db = b1 / left_max - b2 / right_max
    return math.sqrt(0.30 * dr * dr + 0.59 * dg * dg + 0.11 * db * db)


def softmax(values: Sequence[float], temperature: float = 1.0) -> List[float]:
    if not values:
        return []
    scaled = [v * temperature for v in values]
    peak = max(scaled)
    exps = [math.exp(v - peak) for v in scaled]
    total = sum(exps)
    return [v / total for v in exps]


def entropy_normalized(probabilities: Sequence[float]) -> float:
    entropy = 0.0
    for p in probabilities:
        if p > 1e-12:
            entropy -= p * math.log(p)
    return entropy / math.log(len(probabilities))


def build_prototype_states() -> Dict[str, State]:
    states = {}
    for prototype in PROTOTYPES:
        state, _, _ = encode_color(prototype.rgb)
        states[prototype.zh] = state
    return states


PROTOTYPE_STATES = build_prototype_states()


def rank_candidates(rgb: RGB, channel_bits: int = RGB_CHANNEL_BITS) -> Dict[str, object]:
    channel_max = channel_max_for_bits(channel_bits)
    quantum_state, pre_entangled, _ = encode_color(rgb, channel_max)
    decoded_rgb = decode_rotation_rgb(pre_entangled, channel_max)
    channel_errors = [abs(a - b) / channel_max for a, b in zip(rgb, decoded_rgb)]
    roundtrip_mae_normalized = sum(channel_errors) / 3.0
    roundtrip_mae_channel_units = sum(abs(a - b) for a, b in zip(rgb, decoded_rgb)) / 3.0
    roundtrip_mae_8bit_equivalent = roundtrip_mae_normalized * RGB_CHANNEL_MAX

    quantum_kernel = []
    classical_distances = []
    for prototype in PROTOTYPES:
        prototype_state = PROTOTYPE_STATES[prototype.zh]
        quantum_kernel.append(state_fidelity(quantum_state, prototype_state))
        classical_distances.append(
            weighted_rgb_distance(rgb, prototype.rgb, channel_max, RGB_CHANNEL_MAX)
        )

    quantum_probabilities = softmax(quantum_kernel, QUANTUM_TEMPERATURE)
    classical_logits = [-d / CLASSICAL_BANDWIDTH for d in classical_distances]
    classical_probabilities = softmax(classical_logits, 1.0)

    fused = [
        0.65 * q + 0.35 * c
        for q, c in zip(quantum_probabilities, classical_probabilities)
    ]

    order = sorted(range(len(PROTOTYPES)), key=lambda i: fused[i], reverse=True)
    top_index = order[0]
    second_index = order[1]

    quantum_top = max(range(len(PROTOTYPES)), key=lambda i: quantum_probabilities[i])
    classical_top = min(range(len(PROTOTYPES)), key=lambda i: classical_distances[i])

    candidates = []
    for index in order[:5]:
        p = PROTOTYPES[index]
        candidates.append({
            "label_zh": p.zh,
            "label_en": p.en,
            "confidence_percent": round(fused[index] * 100.0, 2),
            "quantum_percent": round(quantum_probabilities[index] * 100.0, 2),
            "classical_percent": round(classical_probabilities[index] * 100.0, 2),
            "rgb_distance": round(classical_distances[index], 4),
            "quantum_fidelity": round(quantum_kernel[index], 6),
        })

    top_confidence = fused[top_index]
    margin = fused[top_index] - fused[second_index]
    normalized_entropy = entropy_normalized(fused)
    bidirectional_agreement = quantum_top == classical_top
    codec_ok = roundtrip_mae_normalized < 1e-6

    adjusted_confidence = top_confidence
    if not bidirectional_agreement:
        adjusted_confidence *= 0.72
    if margin < SMALL_MARGIN:
        adjusted_confidence *= 0.85

    unknown = (
        adjusted_confidence < KNOWN_CONFIDENCE_THRESHOLD
        or margin < TINY_MARGIN
        or (normalized_entropy > HIGH_ENTROPY and adjusted_confidence < 0.65)
    )

    gap_penalty = max(0.0, (KNOWN_CONFIDENCE_THRESHOLD - adjusted_confidence) / KNOWN_CONFIDENCE_THRESHOLD)
    unknown_percent = 100.0 * min(
        0.99,
        0.45 * normalized_entropy
        + 0.35 * gap_penalty
        + 0.20 * (0.0 if bidirectional_agreement else 1.0),
    )

    top = PROTOTYPES[top_index]
    return {
        "input_rgb": list(rgb),
        "decoded_rgb": list(decoded_rgb),
        "rgb_channel_bits": channel_bits,
        "rgb_channel_max": channel_max,
        "measurable_rgb_colors": COLOR_SPACE_TOTALS[channel_bits],
        "roundtrip_mae_normalized": round(roundtrip_mae_normalized, 12),
        "roundtrip_mae_channel_units": round(roundtrip_mae_channel_units, 6),
        "roundtrip_mae_0_255": round(roundtrip_mae_8bit_equivalent, 6),
        "codec_check": "pass" if codec_ok else "fail",
        "quantum_label_zh": PROTOTYPES[quantum_top].zh,
        "quantum_label_en": PROTOTYPES[quantum_top].en,
        "classical_label_zh": PROTOTYPES[classical_top].zh,
        "classical_label_en": PROTOTYPES[classical_top].en,
        "bidirectional_check": "pass" if bidirectional_agreement and codec_ok else "review",
        "bidirectional_agreement": bidirectional_agreement,
        "normalized_entropy": round(normalized_entropy, 6),
        "margin_percent": round(margin * 100.0, 2),
        "top_confidence_percent": round(adjusted_confidence * 100.0, 2),
        "unknown_percent": round(unknown_percent, 2),
        "is_unknown": unknown,
        "label_zh": "未知颜色" if unknown else top.zh,
        "label_en": "unknown" if unknown else top.en,
        "nearest_known_zh": top.zh,
        "nearest_known_en": top.en,
        "candidates": candidates,
        "note": "unknown_percent is a heuristic rejection score, not a calibrated statistical probability.",
        "note_zh": "未知百分数是拒识启发式分数，不是经过数据集校准的真实概率。",
    }


def average_image_color(path: str) -> Tuple[RGB, Optional[RGB]]:
    """读取图片平均色和量化后的主色；需要 Pillow。/ Average and dominant image color; Pillow is optional."""
    try:
        from PIL import Image, ImageStat
    except ImportError as exc:
        raise RuntimeError("鉴别图片需要 Pillow，请先运行：pip install pillow") from exc

    with Image.open(path) as image:
        rgb_image = image.convert("RGB")
        small = rgb_image.resize((32, 32))
        average = tuple(round(value) for value in ImageStat.Stat(small).mean)

        quantized = rgb_image.resize((96, 96)).quantize(colors=5, method=Image.Quantize.MEDIANCUT)
        palette = quantized.getpalette() or []
        color_counts = quantized.getcolors(maxcolors=100000) or []
        if not color_counts or not palette:
            return average, None

        _, palette_index = max(color_counts, key=lambda item: item[0])
        dominant = tuple(palette[palette_index * 3:palette_index * 3 + 3])
        return average, dominant  # type: ignore[return-value]


def parse_hex(value: str, requested_bits: str = "auto") -> Tuple[RGB, int]:
    text = value.strip().lstrip("#")
    if len(text) == 3:
        text = "".join(ch * 2 for ch in text)

    if len(text) == 6:
        channel_bits = 8
        channels = tuple(int(text[i:i + 2], 16) for i in (0, 2, 4))
    elif len(text) == 12:
        channel_bits = 16
        channels = tuple(int(text[i:i + 4], 16) for i in (0, 4, 8))
    else:
        raise ValueError("HEX color must be #RRGGBB for 8-bit or #RRRRGGGGBBBB for 16-bit")

    if requested_bits != "auto" and int(requested_bits) != channel_bits:
        raise ValueError(f"HEX input is {channel_bits}-bit, but --bits requested {requested_bits}")
    return channels, channel_bits  # type: ignore[return-value]


def parse_rgb(value: str, requested_bits: str = "auto") -> Tuple[RGB, int]:
    parts = value.replace("，", ",").split(",")
    if len(parts) != 3:
        raise ValueError("RGB must be like 255,0,0 or 65535,0,0")
    channels = tuple(int(p.strip()) for p in parts)

    if requested_bits == "auto":
        channel_bits = 16 if any(v > RGB_CHANNEL_MAX for v in channels) else 8
    else:
        channel_bits = int(requested_bits)

    channel_max = channel_max_for_bits(channel_bits)
    for value_in_channel in channels:
        if not 0 <= value_in_channel <= channel_max:
            raise ValueError(f"{channel_bits}-bit RGB channels must be between 0 and {channel_max}")
    return channels, channel_bits  # type: ignore[return-value]


def format_hex(rgb: RGB, channel_bits: int) -> str:
    width = channel_bits // 4
    return "#" + "".join(f"{value:0{width}X}" for value in rgb)


def format_human(result: Dict[str, object]) -> str:
    channel_bits = int(result["rgb_channel_bits"])
    input_rgb = tuple(result["input_rgb"])  # type: ignore[arg-type]
    lines = [
        f"输入 RGB：{input_rgb}（{format_hex(input_rgb, channel_bits)}）",
        f"颜色位深：{channel_bits} 位/通道；可表示 RGB 总数：{result['measurable_rgb_colors']}",
    ]
    image_info = result.get("image")
    if isinstance(image_info, dict):
        if "average_rgb" in image_info:
            lines.append(f"图片平均色：{image_info['average_rgb']}")
        if "dominant_rgb" in image_info:
            lines.append(f"量化主色：{image_info['dominant_rgb']}")
    lines.extend([
        f"最终判定：{result['label_zh']} / {result['label_en']}",
        f"最高支持度：{result['top_confidence_percent']}%",
        f"未知/拒识分数：{result['unknown_percent']}%",
        f"量子路径：{result['quantum_label_zh']}；经典路径：{result['classical_label_zh']}",
        f"双向校验：{result['bidirectional_check']}；归一化回读误差：{result['roundtrip_mae_normalized']}",
        "候选：",
    ])
    for item in result["candidates"][:3]:  # type: ignore[index]
        lines.append(
            f"  - {item['label_zh']} {item['label_en']}: "
            f"融合 {item['confidence_percent']}% "
            f"(量子 {item['quantum_percent']}%, 经典 {item['classical_percent']}%)"
        )
    return "\n".join(lines)


def run_self_test() -> None:
    if len(PROTOTYPES) != 40:
        raise AssertionError(f"expected 40 prototypes, got {len(PROTOTYPES)}")
    if COLOR_SPACE_TOTALS[8] != 16_777_216:
        raise AssertionError("8-bit RGB color-space total changed unexpectedly")
    if COLOR_SPACE_TOTALS[16] != 281_474_976_710_656:
        raise AssertionError("16-bit RGB color-space total changed unexpectedly")

    hex8, bits8 = parse_hex("#D6AF37")
    if bits8 != 8 or hex8 != (214, 175, 55):
        raise AssertionError("8-bit HEX parsing failed")
    hex16, bits16 = parse_hex("#D6D6AFAF3737")
    if bits16 != 16 or hex16 != (54998, 44975, 14135):
        raise AssertionError("16-bit HEX parsing failed")
    rgb16, rgb_bits16 = parse_rgb("54998,44975,14135")
    if rgb_bits16 != 16 or rgb16 != hex16:
        raise AssertionError("16-bit RGB parsing failed")

    state, _, _ = encode_color((12, 200, 90))
    norm = sum(abs(a) ** 2 for a in state)
    if abs(norm - 1.0) > 1e-9:
        raise AssertionError(f"state not normalized: {norm}")

    samples = [
        ((225, 28, 32), "红色"),
        ((214, 175, 55), "金色"),
        ((24, 42, 84), "藏青色"),
        ((0, 139, 139), "青绿色"),
    ]
    sample_results = {}
    for rgb, expected in samples:
        result = rank_candidates(rgb)
        if result["quantum_label_zh"] != expected or result["classical_label_zh"] != expected:
            raise AssertionError(f"{expected} classification failed: {result}")
        if result["codec_check"] != "pass":
            raise AssertionError("rotation codec failed")
        sample_results[expected] = {
            "label": result["label_zh"],
            "confidence": result["top_confidence_percent"],
            "bidirectional": result["bidirectional_check"],
        }

    gold8 = (214, 175, 55)
    gold16 = tuple((value << 8) | value for value in gold8)
    result8 = rank_candidates(gold8, 8)
    result16 = rank_candidates(gold16, 16)
    if result16["label_zh"] != "金色" or result16["bidirectional_check"] != "pass":
        raise AssertionError(f"16-bit gold classification failed: {result16}")
    if abs(float(result8["top_confidence_percent"]) - float(result16["top_confidence_percent"])) > 1e-6:
        raise AssertionError("8-bit and expanded 16-bit confidence should match")

    print(json.dumps({
        "self_test": "pass",
        "prototypes": len(PROTOTYPES),
        "color_space_totals": COLOR_SPACE_TOTALS,
        "decision_labels_including_unknown": len(PROTOTYPES) + 1,
        "state_norm": norm,
        "samples": sample_results,
    }, ensure_ascii=False, indent=2))


def main(argv: Optional[Sequence[str]] = None) -> int:
    parser = argparse.ArgumentParser(description="Three-qubit state-vector color classifier")
    parser.add_argument("--hex", help="8位 #RRGGBB 或16位 #RRRRGGGGBBBB 十六进制颜色")
    parser.add_argument("--rgb", help="RGB 颜色，例如 214,39,40 或 54998,10023,10280")
    parser.add_argument("--bits", choices=("auto", "8", "16"), default="auto", help="RGB 通道位深，默认自动识别")
    parser.add_argument("--image", help="图片路径；普通图片按8位RGB处理并识别量化主色")
    parser.add_argument("--json", action="store_true", help="输出 JSON")
    parser.add_argument("--self-test", action="store_true", help="运行内置数值自测")
    args = parser.parse_args(argv)

    if args.self_test:
        run_self_test()
        return 0

    rgb: Optional[RGB] = None
    channel_bits = RGB_CHANNEL_BITS
    image_info: Dict[str, object] = {}

    if args.hex:
        rgb, channel_bits = parse_hex(args.hex, args.bits)
    elif args.rgb:
        rgb, channel_bits = parse_rgb(args.rgb, args.bits)
    elif args.image:
        average, dominant = average_image_color(args.image)
        channel_bits = RGB_CHANNEL_BITS
        image_info = {
            "average_rgb": list(average),
            "rgb_channel_bits": channel_bits,
            "measurable_rgb_colors": COLOR_SPACE_TOTALS[channel_bits],
        }
        if dominant is not None:
            rgb = dominant
            image_info["dominant_rgb"] = list(dominant)
        else:
            rgb = average
    else:
        parser.print_help()
        return 2

    result = rank_candidates(rgb, channel_bits)
    result["image"] = image_info
    result["named_label_count"] = len(PROTOTYPES)
    result["decision_label_count"] = len(PROTOTYPES) + 1

    if args.json:
        print(json.dumps(result, ensure_ascii=False, indent=2))
    else:
        print(format_human(result))
    return 0


if __name__ == "__main__":
    sys.exit(main())
