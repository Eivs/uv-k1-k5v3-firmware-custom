#!/usr/bin/env python3
"""
Generate 16x16 Chinese font data for the UV-K1/K5 V3 firmware.

This script scans language.c for unique Chinese characters (Unicode codepoints
in the CJK Unified Ideographs range), renders them as 16x16 bitmaps using
PIL/Pillow, and outputs font_cn.c with the glyph data in the firmware's
vertical-byte pixel format.

Usage:
    python3 tools/gen_cn_font.py [--font FONT_PATH] [--size 16]

Requirements:
    pip install Pillow

The output replaces App/font_cn.c with real glyph data.
"""

import os
import re
import sys
import argparse
from pathlib import Path

try:
    from PIL import Image, ImageFont, ImageDraw
except ImportError:
    print("Error: Pillow is required. Install with: pip install Pillow")
    sys.exit(1)

# Project root
ROOT = Path(__file__).resolve().parent.parent

# Source file to scan for Chinese characters
LANG_SRC = ROOT / "App" / "language.c"

# Output file
OUTPUT = ROOT / "App" / "font_cn.c"

# CJK Unicode ranges to extract
CJK_RANGES = [
    (0x4E00, 0x9FFF),   # CJK Unified Ideographs
    (0x3400, 0x4DBF),   # CJK Unified Ideographs Extension A
    (0xF900, 0xFAFF),   # CJK Compatibility Ideographs
    (0xFF00, 0xFFEF),   # Halfwidth and Fullwidth Forms
    (0x3000, 0x303F),   # CJK Symbols and Punctuation
]

# Additional ASCII characters that might appear in Chinese strings
ASCII_ALLOWED = set(range(0x20, 0x7F))


def extract_codepoints(text: str) -> set[int]:
    """Extract unique non-ASCII Unicode codepoints from text."""
    codepoints = set()
    for ch in text:
        cp = ord(ch)
        if cp >= 128:  # Non-ASCII
            codepoints.add(cp)
    return codepoints


def is_cjk(cp: int) -> bool:
    """Check if a codepoint is in the CJK range."""
    for lo, hi in CJK_RANGES:
        if lo <= cp <= hi:
            return True
    return False


def scan_source_file(filepath: Path) -> set[int]:
    """Scan language.c for unique CJK codepoints."""
    if not filepath.exists():
        print(f"Warning: {filepath} not found. No characters extracted.")
        return set()

    text = filepath.read_text(encoding="utf-8")
    all_cp = extract_codepoints(text)
    cjk_cp = {cp for cp in all_cp if is_cjk(cp)}
    non_cjk = all_cp - cjk_cp

    if non_cjk:
        print(f"  Non-CJK codepoints (will be included): {len(non_cjk)}")
        for cp in sorted(non_cjk):
            print(f"    U+{cp:04X} ({chr(cp)})")
        cjk_cp.update(non_cjk)

    return cjk_cp


def render_glyph(char: str, font: ImageFont.FreeTypeFont | ImageFont.ImageFont,
                 size: int) -> list[int]:
    """Render a single character as a monochrome bitmap.

    Returns a list of 32 bytes (16 columns x 2 pages of 8 rows).
    Byte format: vertical, bit 0 = top pixel.
    """
    # Create grayscale image
    img = Image.new("L", (size, size), 0)  # Black background
    draw = ImageDraw.Draw(img)

    # Center the character
    bbox = draw.textbbox((0, 0), char, font=font)
    text_w = bbox[2] - bbox[0]
    text_h = bbox[3] - bbox[1]
    x = (size - text_w) // 2 - bbox[0]
    y = (size - text_h) // 2 - bbox[1]

    draw.text((x, y), char, fill=255, font=font)

    # Convert to vertical-byte format
    # For a 16x16 glyph: 16 columns, 2 pages of 8 rows each
    bytes_data = []
    for page in range(2):  # Page 0 = top 8 rows, Page 1 = bottom 8 rows
        for col in range(size):
            byte_val = 0
            for row_offset in range(8):
                y_pos = page * 8 + row_offset
                if y_pos < size:
                    pixel = img.getpixel((col, y_pos))
                    if pixel > 128:  # Threshold for white pixel
                        byte_val |= (1 << row_offset)
            bytes_data.append(byte_val)

    return bytes_data


def find_font(size: int, font_path: str | None) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    """Find a suitable CJK font."""
    if font_path:
        if os.path.exists(font_path):
            return ImageFont.truetype(font_path, size)
        print(f"Error: Font not found: {font_path}")
        sys.exit(1)

    # Try common CJK fonts
    candidates = [
        # macOS
        "/System/Library/Fonts/PingFang.ttc",
        "/System/Library/Fonts/STHeiti Light.ttc",
        "/System/Library/Fonts/Hiragino Sans GB.ttc",
        # Linux
        "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/truetype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc",
        "/usr/share/fonts/truetype/wqy/wqy-microhei.ttc",
        "/usr/share/fonts/truetype/droid/DroidSansFallbackFull.ttf",
        # Windows
        "C:\\Windows\\Fonts\\msyh.ttc",
        "C:\\Windows\\Fonts\\simsun.ttc",
    ]

    for path in candidates:
        if os.path.exists(path):
            print(f"  Using font: {path}")
            return ImageFont.truetype(path, size)

    print("Warning: No CJK font found. Using PIL default font (may not support Chinese).")
    print("  Specify a font with --font PATH")
    return ImageFont.load_default()


def generate_font_c(codepoints: set[int], font: ImageFont.FreeTypeFont | ImageFont.ImageFont,
                    size: int) -> str:
    """Generate the font_cn.c source file content."""
    sorted_cps = sorted(codepoints)
    glyphs = {}
    offset = 0

    print(f"  Rendering {len(sorted_cps)} glyphs...")
    for i, cp in enumerate(sorted_cps):
        char = chr(cp)
        glyph_bytes = render_glyph(char, font, size)
        glyphs[cp] = (offset, glyph_bytes)
        offset += len(glyph_bytes)

        if (i + 1) % 100 == 0:
            print(f"    {i + 1}/{len(sorted_cps)}...")

    total_data_size = offset

    # Build lookup table entries
    map_entries = []
    for cp in sorted_cps:
        off, _ = glyphs[cp]
        map_entries.append(f"    {{0x{cp:04X}, {off}}},")

    # Build glyph data hex
    glyph_lines = []
    for cp in sorted_cps:
        _, gbytes = glyphs[cp]
        glyph_lines.append(f"    // U+{cp:04X} ({chr(cp)})")
        hex_bytes = ", ".join(f"0x{b:02X}" for b in gbytes)
        glyph_lines.append(f"    {hex_bytes},")

    source = f"""/* Copyright 2025 Dual Tachyon
 * https://github.com/DualTachyon
 *
 * This file is auto-generated by tools/gen_cn_font.py.
 * DO NOT EDIT MANUALLY.
 *
 * Contains {len(sorted_cps)} glyphs at 16x16 pixels each.
 * Total glyph data: {total_data_size} bytes.
 */

#include <stddef.h>
#include "font_cn.h"

const cn_char_entry_t gCNCharMap[] = {{
{chr(10).join(map_entries)}
}};

const uint16_t gCNCharCount = {len(sorted_cps)};

const uint8_t gCNGlyphData[] = {{
{chr(10).join(glyph_lines)}
}};

// UTF-8 decoder: returns Unicode codepoint and sets *byte_len
uint32_t UTF8_Decode(const char *s, uint8_t *byte_len)
{{
    if (s == NULL) {{
        *byte_len = 0;
        return 0;
    }}

    uint8_t c = (uint8_t)s[0];

    if (c < 0x80) {{
        *byte_len = 1;
        return c;
    }}

    if ((c & 0xE0) == 0xC0) {{
        if ((uint8_t)s[1] == 0) {{ *byte_len = 0; return 0; }}
        *byte_len = 2;
        return ((uint32_t)(c & 0x1F) << 6) | ((uint32_t)s[1] & 0x3F);
    }}

    if ((c & 0xF0) == 0xE0) {{
        if ((uint8_t)s[1] == 0 || (uint8_t)s[2] == 0) {{ *byte_len = 0; return 0; }}
        *byte_len = 3;
        return ((uint32_t)(c & 0x0F) << 12)
             | ((uint32_t)(s[1] & 0x3F) << 6)
             |  (uint32_t)(s[2] & 0x3F);
    }}

    if ((c & 0xF8) == 0xF0) {{
        if ((uint8_t)s[1] == 0 || (uint8_t)s[2] == 0 || (uint8_t)s[3] == 0) {{ *byte_len = 0; return 0; }}
        *byte_len = 4;
        return ((uint32_t)(c & 0x07) << 18)
             | ((uint32_t)(s[1] & 0x3F) << 12)
             | ((uint32_t)(s[2] & 0x3F) << 6)
             |  (uint32_t)(s[3] & 0x3F);
    }}

    *byte_len = 0;
    return 0;
}}

// Binary search for a Unicode codepoint in the glyph map
uint16_t CNFont_FindGlyph(uint32_t codepoint)
{{
    if (gCNCharCount == 0)
        return 0xFFFF;

    uint16_t lo = 0;
    uint16_t hi = gCNCharCount - 1;

    while (lo <= hi) {{
        uint16_t mid = lo + (hi - lo) / 2;
        uint32_t cp = gCNCharMap[mid].codepoint;

        if (cp == codepoint)
            return (uint16_t)gCNCharMap[mid].glyph_offset;
        else if (cp < codepoint)
            lo = mid + 1;
        else
            hi = mid - 1;
    }}

    return 0xFFFF;
}}
"""
    return source


def main():
    parser = argparse.ArgumentParser(description="Generate Chinese font data for UV-K1/K5 V3 firmware")
    parser.add_argument("--font", help="Path to TrueType/OpenType CJK font file")
    parser.add_argument("--size", type=int, default=16, help="Font size in pixels (default: 16)")
    args = parser.parse_args()

    print("=== Chinese Font Generator for UV-K1/K5 V3 ===")
    print()

    # Step 1: Scan for characters
    print(f"Scanning {LANG_SRC} for Chinese characters...")
    codepoints = scan_source_file(LANG_SRC)

    if not codepoints:
        print("No Chinese characters found. Nothing to do.")
        return

    print(f"  Total unique codepoints: {len(codepoints)}")
    print()

    # Step 2: Find font
    print("Finding CJK font...")
    font = find_font(args.size, args.font)
    print()

    # Step 3: Generate
    print("Generating font_cn.c...")
    source = generate_font_c(codepoints, font, args.size)
    output_path = Path(OUTPUT)
    output_path.write_text(source, encoding="utf-8")
    print(f"  Written to: {output_path}")
    print(f"  File size: {output_path.stat().st_size:,} bytes")
    print()
    print("Done!")


if __name__ == "__main__":
    main()
