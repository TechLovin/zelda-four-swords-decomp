/* Functions from 0x801F681C to 0x801F6884, found by decomp-toolkit. */
#include "common.h"

extern const u16 lbl_8053F800[4];
u16 fn_801F6874(s32 direction) {
    return lbl_8053F800[direction & 3];
}
