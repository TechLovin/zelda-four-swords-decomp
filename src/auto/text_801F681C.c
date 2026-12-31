/* Functions from 0x801F681C to 0x801F6884, found by decomp-toolkit. */
#include "common.h"

extern const u16 lbl_8053F800[4];
s32 fn_801F681C(u16 angle) {
    s32 direction = 1;

    if (angle < 0x2000 || angle >= 0xE000) {
        direction = 2;
    } else if (angle >= 0x2000 && angle < 0x6000) {
        direction = 0;
    } else if (angle >= 0x6000 && angle <= 0xA000) {
        direction = 3;
    }
    return direction;
}

u16 fn_801F6874(s32 direction) {
    return lbl_8053F800[direction & 3];
}
