/* Copyright 2025 Dual Tachyon
 * https://github.com/DualTachyon
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 *     Unless required by applicable law or agreed to in writing, software
 *     distributed under the License is distributed on an "AS IS" BASIS,
 *     WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *     See the License for the specific language governing permissions and
 *     limitations under the License.
 */

#ifndef FONT_CN_H
#define FONT_CN_H

#include <stdint.h>

#define CN_FONT_WIDTH  16
#define CN_FONT_HEIGHT 16
#define CN_FONT_BYTES  32  // 16 columns x 2 pages (8+8 rows)

typedef struct {
    uint32_t codepoint;
    uint32_t glyph_offset;
} cn_char_entry_t;

extern const cn_char_entry_t gCNCharMap[];
extern const uint16_t        gCNCharCount;
extern const uint8_t         gCNGlyphData[];

uint32_t UTF8_Decode(const char *s, uint8_t *byte_len);
uint16_t CNFont_FindGlyph(uint32_t codepoint);

#endif
