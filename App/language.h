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

#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <stdint.h>

enum {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1
};

extern uint8_t gLanguage;

const char *LANG_GetMenuName(uint8_t menu_id);
const char *LANG_GetSubOption(const char *en_str);

#endif
