/* Functions from 0x801C5660 to 0x801C5680, found by decomp-toolkit. */
#include "common.h"

u32 fn_801C5660(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    return ((arg4 << 20) & 0x0FF00000) | ((arg3 << 12) & 0xF000) | ((arg2 << 8) & 0xF00) | ((arg1 << 5) & 0xE0) |
           (arg0 & 0x1F);
}
