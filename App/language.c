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

#include "language.h"
#include "ui/menu.h"
#include <string.h>

#ifdef ENABLE_FEAT_F4HWN

uint8_t gLanguage = LANG_ENGLISH;

typedef struct {
    uint8_t     menu_id;
    const char *name_en;
    const char *name_cn;
} menu_name_t;

typedef struct {
    const char *en;
    const char *cn;
} subopt_t;

// ---- Menu name translations ----
// Ordered by menu_id for maintainability; lookup is linear but menus are small.

static const menu_name_t gMenuNameTable[] = {
    // Main/visible menu items (menu_id order)
    // English: descriptive 8-14 char names. Chinese: 3-5 char names at 16x16.
    {MENU_SQL,       "Squelch Level",       "静噪等级"},
    {MENU_STEP,      "Frequency Step",      "频率步进"},
    {MENU_TXP,       "TX Power",            "发射功率"},
    {MENU_R_DCS,     "RX DCS Code",         "接收DCS码"},
    {MENU_R_CTCS,    "RX CTCSS Tone",       "接收亚音频"},
    {MENU_T_DCS,     "TX DCS Code",         "发射DCS码"},
    {MENU_T_CTCS,    "TX CTCSS Tone",       "发射亚音频"},
    {MENU_SFT_D,     "TX Offset Dir",       "频偏方向"},
    {MENU_OFFSET,    "TX Offset Freq",      "频偏频率"},
    {MENU_TOT,       "TX Timeout",          "发射限时"},
    {MENU_W_N,       "Bandwidth",           "带宽选择"},
#ifndef ENABLE_FEAT_F4HWN
    {MENU_SCR,       "Scrambler",           "扰频器"},
#endif
    {MENU_BCL,       "Busy Chan Lock",      "忙信道锁定"},
#ifdef ENABLE_FEAT_F4HWN
    {MENU_TX_LOCK,   "TX Lock",             "发射锁定"},
#endif
    {MENU_MEM_CH,    "Save Channel",        "保存信道"},
    {MENU_DEL_CH,    "Delete Channel",      "删除信道"},
    {MENU_MEM_NAME,  "Channel Name",        "信道名称"},
    {MENU_LIST_CH,   "Channel Scan List",   "信道扫描列表"},
    {MENU_S_LIST,    "Scan List",           "扫描列表"},
    {MENU_S_PRI,     "Scan Priority",       "优先扫描"},
    {MENU_S_PRI_CH_1,"Priority Chan 1",     "优先信道1"},
    {MENU_S_PRI_CH_2,"Priority Chan 2",     "优先信道2"},
    {MENU_SC_REV,    "Scan Resume",         "扫描恢复"},
    {MENU_MDF,       "Chan Display",        "信道显示"},
    {MENU_SAVE,      "Battery Save",        "电池省电"},
    {MENU_VOX,       "VOX Level",           "声控等级"},
    {MENU_ABR,       "Backlight Time",      "背光时间"},
    {MENU_ABR_MIN,   "Backlight Min",       "最低亮度"},
    {MENU_ABR_MAX,   "Backlight Max",       "最高亮度"},
    {MENU_ABR_ON_TX_RX, "Backlight TX/RX",  "收发背光"},
    {MENU_TDR,       "RX Mode",             "接收模式"},
    {MENU_BEEP,      "Keypad Beep",         "按键蜂鸣"},
#ifdef ENABLE_VOICE
    {MENU_VOICE,     "Voice Prompt",        "语音提示"},
#endif
    {MENU_AUTOLK,    "Auto Key Lock",       "自动键锁"},
    {MENU_STE,       "Tail Eliminator",     "消除尾音"},
    {MENU_RP_STE,    "Repeater Tail Eli",   "中继消尾音"},
    {MENU_MIC,       "Mic Sensitivity",     "麦克灵敏度"},
    {MENU_MIC_BAR,   "Mic Bar Display",     "麦克显示条"},
    {MENU_COMPAND,   "Compander",           "压扩器"},
    {MENU_1_CALL,    "One-Key Call",        "一键呼叫"},
#ifdef ENABLE_ALARM
    {MENU_AL_MOD,    "Alarm Mode",          "警报模式"},
#endif
#ifdef ENABLE_DTMF_CALLING
    {MENU_ANI_ID,    "ANI ID Code",         "ANI识别码"},
#endif
    {MENU_UPCODE,    "DTMF Up Code",        "发射前DTMF码"},
    {MENU_DWCODE,    "DTMF Down Code",      "发射后DTMF码"},
    {MENU_PTT_ID,    "PTT ID Mode",         "PTT识别模式"},
    {MENU_D_ST,      "DTMF Side Tone",      "DTMF侧音"},
#ifdef ENABLE_DTMF_CALLING
    {MENU_D_RSP,     "DTMF Response",       "DTMF响应"},
    {MENU_D_HOLD,    "DTMF Hold Time",      "DTMF保持时间"},
#endif
    {MENU_D_PRE,     "DTMF Preload",        "DTMF预载时间"},
#ifdef ENABLE_DTMF_CALLING
    {MENU_D_DCD,     "DTMF Decoding",       "DTMF解码"},
    {MENU_D_LIST,    "DTMF Contact",        "DTMF联系人"},
#endif
    {MENU_D_LIVE_DEC,"Live DTMF Decode",    "实时DTMF解码"},
    {MENU_PONMSG,    "Power-On Display",    "开机显示"},
    {MENU_ROGER,     "Roger Beep",          "结束提示音"},
#ifdef ENABLE_FEAT_F4HWN
    {MENU_VOL,       "System Info",         "系统信息"},
#else
    {MENU_VOL,       "Battery Voltage",     "电池电压"},
#endif
    {MENU_BAT_TXT,   "Battery Display",     "电量显示"},
    {MENU_AM,        "Modulation Mode",     "解调模式"},
#ifdef ENABLE_AM_FIX
    {MENU_AM_FIX,    "AM Fix",              "AM修正"},
#endif
#ifndef ENABLE_FEAT_F4HWN
    {MENU_NOAA_S,    "NOAA Auto Scan",      "气象自动扫描"},
#endif
    {MENU_RESET,     "Factory Reset",       "恢复出厂"},
#ifdef ENABLE_FEAT_F4HWN
    {MENU_SET_PWR,   "User Power Level",    "自定义功率"},
    {MENU_SET_PTT,   "PTT Mode",            "PTT按键模式"},
    {MENU_SET_TOT,   "TOT Alert Mode",      "超时警报模式"},
    {MENU_SET_EOT,   "EOT Alert Mode",      "结束警报模式"},
    {MENU_SET_CTR,   "LCD Contrast",        "屏幕对比度"},
    {MENU_SET_INV,   "LCD Invert",          "屏幕反色"},
    {MENU_SET_LCK,   "Key Lock Scope",      "键盘锁范围"},
    {MENU_SET_MET,   "S-Meter Style",       "S表样式"},
    {MENU_SET_GUI,   "GUI Style",           "界面样式"},
    {MENU_SET_TMR,   "RX/TX Timer",         "收发计时器"},
#ifdef ENABLE_FEAT_F4HWN_SLEEP
    {MENU_SET_OFF,   "Auto Sleep",          "自动休眠"},
#endif
#ifdef ENABLE_FEAT_F4HWN_NARROWER
    {MENU_SET_NFM,   "Narrow FM Mode",      "窄带模式"},
#endif
#ifdef ENABLE_FEAT_F4HWN_VOL
    {MENU_SET_VOL,   "Audio Volume",        "音频音量"},
#endif
#ifdef ENABLE_FEAT_F4HWN_RESCUE_OPS
    {MENU_SET_KEY,   "Rescue Key",          "救援按键"},
#endif
#ifdef ENABLE_NOAA
    {MENU_NOAA_S,    "NOAA Weather",        "气象频道"},
#endif
#ifdef ENABLE_FEAT_F4HWN_SCAN_FASTER
    {MENU_SET_SCN,   "Scan Engine",         "扫描引擎"},
#endif
    {MENU_LANGUAGE,  "Language",            "界面语言"},
#endif
    // Hidden menu items
    {MENU_F_LOCK,    "Frequency Lock",      "频率锁定"},
#ifndef ENABLE_FEAT_F4HWN
    {MENU_200TX,     "TX Enable 200MHz",    "允许200MHz发射"},
    {MENU_350TX,     "TX Enable 350MHz",    "允许350MHz发射"},
    {MENU_500TX,     "TX Enable 500MHz",    "允许500MHz发射"},
#endif
    {MENU_350EN,     "350MHz RX Enable",    "350MHz接收"},
#ifndef ENABLE_FEAT_F4HWN
    {MENU_SCREN,     "Scrambler Enable",    "扰频器开关"},
#endif
#ifdef ENABLE_F_CAL_MENU
    {MENU_F_CALI,    "Freq Calibration",    "频率校准"},
#endif
    {MENU_BATCAL,    "Battery Calibrate",   "电池校准"},
    {MENU_BATTYP,    "Battery Type",        "电池类型"},
    {MENU_SET_NAV,   "Navigation Style",    "导航方式"},
    {MENU_F1SHRT,    "Side Key 1 Short",    "侧键1短按"},
    {MENU_F1LONG,    "Side Key 1 Long",     "侧键1长按"},
    {MENU_F2SHRT,    "Side Key 2 Short",    "侧键2短按"},
    {MENU_F2LONG,    "Side Key 2 Long",     "侧键2长按"},
    {MENU_MLONG,     "Menu Key Long",       "菜单键长按"},
    // Sentinel
    {0xFF,           NULL,       NULL},
};

// ---- Sub-menu option translations ----

static const subopt_t gSubOptTable[] = {
    // -- Basic ON/OFF --
    {"OFF",      "关"},
    {"ON",       "开"},

    // -- Bandwidth (W/N) --
    {"WIDE",     "宽带(25kHz)"},
    {"NARROW",   "窄带(12.5kHz)"},
    {"NARROWER", "超窄带"},

    // -- Power-On Display (POnMsg) --
    {"ALL",      "全部显示"},
    {"SOUND",    "仅声音"},
    {"FULL",     "全屏"},
    {"MESSAGE",  "欢迎信息"},
    {"VOLTAGE",  "电压电量"},
    {"LOGO",     "自定义Logo"},
    {"NONE",     "不显示"},

    // -- Scan Resume (ScnRev) --
    {"STOP",     "停止扫描"},
    {"CARRIER",  "载波(250ms-20s)"},
    {"TIMEOUT",  "超时(5s-2min)"},

    // -- Roger Beep --
    {"ROGER",    "蛙鸣音"},
    {"MDC",      "MDC信令"},

    // -- TX Power (TXP) --
    {"USER",     "自定义(User)"},
    {"LOW 1",    "微功1(<20mW)"},
    {"LOW 2",    "微功2(~125mW)"},
    {"LOW 3",    "微功3(~250mW)"},
    {"LOW 4",    "微功4(~500mW)"},
    {"LOW 5",    "微功5(~1W)"},
    {"MID",      "中等(~2W)"},
    {"HIGH",     "高功(~5W)"},

    // -- PTT Mode (SetPTT) --
    {"CLASSIC",  "经典模式"},
    {"ONEPUSH",  "单按锁定"},

    // -- Alert modes (TOT/EOT) --
    {"SOUND",    "声音提示"},
    {"VISUAL",   "屏幕提示"},

    // -- Key Lock Scope (SetLck) --
    {"KEYS",     "仅锁按键"},
    {"KEYS+PTT", "锁定按键+PTT"},

    // -- S-Meter / GUI (SetMet/SetGUI) --
    {"TINY",     "小字体风格"},
    {"CLASSIC",  "经典风格"},

    // -- Scan Engine (SetScn) --
    {"NORMAL",   "标准扫描"},
    {"FAST",     "快速扫描(RSSI预检)"},

    // -- RX Mode (TDR/RxMode) --
    {"MAIN ONLY",        "主频收发(MO)"},
    {"MAIN\nONLY",       "主频收发(MO)"},
    {"DUAL RX\nRESPOND", "双频响应(DWR)"},
    {"CROSS\nBAND",      "跨段收发(XB)"},
    {"MAIN TX\nDUAL RX", "主发双收(DW)"},

    // -- Channel Display (MDF) --
    {"FREQ",             "频率"},
    {"CHANNEL\nNUMBER",  "信道编号"},
    {"NAME",             "信道名称"},
    {"NAME\n+\nFREQ",    "名称+频率"},

    // -- Battery Text (BatTxt) --
    {"NONE",     "不显示"},
    {"VOLTAGE",  "电压"},
    {"PERCENT",  "百分比"},

    // -- Battery Type (BatTyp) --
    {"1600mAh K5",       "K5 1600mAh"},
    {"2200mAh K5",       "K5 2200mAh"},
    {"3500mAh K5",       "K5 3500mAh"},
    {"1400mAh K1",       "K1 1400mAh"},
    {"2500mAh K1",       "K1 2500mAh"},

    // -- RX Audio FM (SetRxA) --
    {"FLAT",    "平直(低增益)"},
    {"CLEAN",   "干净(默认)"},
    {"BOOST",   "增强(弱信号)"},
    {"MAX",     "最大(外接喇叭)"},
    // -- RX Audio AM --
    {"SHARP",   "锐利(窄中频)"},
    {"STOCK",   "标准(原厂)"},
    {"OPEN",    "开阔(宽中频)"},

    // -- Reset --
    {"VFO",     "仅清除信道"},
    {"ALL",     "全部重置"},

    // -- BLTxRx --
    {"TX",      "发射时亮"},
    {"RX",      "接收时亮"},
    {"TX/RX",   "收发均亮"},

    // -- PTT ID --
    {"UP CODE",       "发送前码"},
    {"DOWN CODE",     "发送后码"},
    {"UP+DOWN\nCODE", "前后均发"},
    {"APOLLO\nQUINDAR","阿波罗信令"},

    // -- Voice Language --
    {"CHI",     "中文语音"},
    {"ENG",     "英文语音"},

    // -- DTMF Response --
    {"DO\nNOTHING",   "不响应"},
    {"RING",           "响铃"},
    {"REPLY",          "自动回复"},
    {"BOTH",           "响铃+回复"},

    // -- Navigation (SetNav) --
    {"LEFT\nRIGHT\nUV-K1",    "左右(K1适用)"},
    {"UP\nDOWN\nUV-K5(8)",    "上下(K5适用)"},

    // -- Alarm --
    {"SITE",        "现场警报"},
    {"TONE",        "音调警报"},

    // -- Side Key Functions --
    {"FLASH\nLIGHT", "手电筒"},
    {"POWER",        "功率切换"},
    {"MONITOR",      "监听"},
    {"SCAN",         "扫描"},
    {"FM RADIO",     "FM收音机"},
    {"1750Hz",       "1750Hz音调"},
    {"REGA\nALARM",  "REGA警报"},
    {"REGA\nTEST",   "REGA测试"},
    {"LOCK\nKEYPAD", "锁定键盘"},
    {"VFO A\nVFO B", "VFO A/B切换"},
    {"VFO\nMEM",     "VFO/信道切换"},
    {"MODE",         "解调模式切换"},
    {"BLMIN\nTMP OFF","暂关最低亮度"},
    {"RX MODE",      "接收模式"},
    {"MAIN ONLY",    "仅主频"},
    {"PTT",          "PTT发射"},
    {"WIDE\nNARROW", "宽窄带切换"},
    {"MUTE",         "静音"},
    {"RxA",          "音频配置"},
    {"POWER\nHIGH",  "高功率"},
    {"REMOVE\nOFFSET","取消频偏"},
    {"BEAM",         "定向发射"},

    // -- RescueOps Keys (SetKey) --
    {"KEY_MENU",    "Menu键"},
    {"KEY_UP",      "上键"},
    {"KEY_DOWN",    "下键"},
    {"KEY_EXIT",    "Exit键"},
    {"KEY_STAR",    "*键"},

    // -- Frequency Lock (F Lock) plans --
    {"DEFAULT+\n137-174\n400-470","默认+(137-174/400-470)"},
    {"FCC HAM\n144-148\n420-450","FCC业余(144-148/420-450)"},
    {"CA HAM\n144-148\n430-450", "加拿大业余(144-148/430-450)"},
    {"CE HAM\n144-146\n430-440","欧洲业余(144-146/430-440)"},
    {"GB HAM\n144-148\n430-440","英国业余(144-148/430-440)"},
    {"137-174\n400-430",        "限137-174/400-430"},
    {"137-174\n400-438",        "限137-174/400-438"},
    {"PMR 446",                  "PMR446免许"},
    {"GMRS\nFRS\nMURS",         "GMRS/FRS/MURS"},
    {"DISABLE\nALL",             "全部禁发"},
    {"UNLOCK\nALL",              "全部解锁"},

    // -- Misc UI strings --
    {"N/A",       "不可用"},
    {"READ\nMANUAL","请阅读手册"},
    {"Inside\nF Lock\nPlan","在锁定范围内"},
    {"SURE?",     "确认?"},
    {"WAIT!",     "等待!"},
    {"English",   "English"},
    {"中文",      "中文"},

    {NULL,        NULL},
};

const char *LANG_GetMenuName(uint8_t menu_id)
{
    for (uint8_t i = 0; gMenuNameTable[i].menu_id != 0xFF; i++)
    {
        if (gMenuNameTable[i].menu_id == menu_id)
        {
            if (gLanguage == LANG_CHINESE && gMenuNameTable[i].name_cn)
                return gMenuNameTable[i].name_cn;
            return gMenuNameTable[i].name_en;
        }
    }
    return "";
}

const char *LANG_GetSubOption(const char *en_str)
{
    if (gLanguage == LANG_ENGLISH || en_str == NULL)
        return en_str;

    for (uint8_t i = 0; gSubOptTable[i].en != NULL; i++)
    {
        if (strcmp(gSubOptTable[i].en, en_str) == 0)
            return gSubOptTable[i].cn;
    }
    return en_str;
}

#endif
