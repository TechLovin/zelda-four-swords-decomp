/* Functions from 0x803074A4 to 0x803075AC, found by decomp-toolkit. */
#include "common.h"

s32 fn_803074A4(s32 arg0, s32 arg1) {
    if (arg0 == 2) {
        if (arg1 >= 0x39 && arg1 < 0x45) {
            return 4;
        }
        if (arg1 >= 0 && arg1 < 0x25) {
            return -1;
        }
        if (arg1 >= 0x200) {
            return 1;
        }
        return 0;
    }
    if (arg0 == 0 || arg0 == 1) {
        if ((arg1 >= 0xC0 && arg1 < 0xD3) || (arg1 >= 0x155 && arg1 < 0x158)) {
            return 3;
        }
        if (arg1 >= 0x37 && arg1 < 0x41) {
            return 2;
        }
        if (arg1 >= 0x3CD && arg1 < 0x3CE) {
            return -1;
        }
        if (arg1 >= 0x2A3 && arg1 < 0x2AA) {
            return 4;
        }
        if (arg1 >= 0x34C && arg1 < 0x37C) {
            return 4;
        }
        if (arg0 == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}
