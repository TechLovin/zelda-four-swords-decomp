/* Functions from 0x801EE3C0 to 0x801EE434, found by decomp-toolkit. */
#include "common.h"

BOOL fn_801EE3C0(u16 id) {
    if (id == 0x68 || id == 0x69 || id == 0x6A || id == 0x6B || id == 0x70 || id == 0x71 || id == 0xAA || id == 0xAB ||
        id == 0x159 || id == 0x74 || id == 0x75 || id == 0x146 || id == 0xFA || id == 0x4E) {
        return TRUE;
    }
    return FALSE;
}
