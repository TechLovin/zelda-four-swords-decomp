/* Functions from 0x80033730 to 0x800355BC, found by decomp-toolkit. */
#include "common.h"

extern void fn_8003872C(void* obj, u16 value);
extern void fn_80037FC8(void* obj, s16* values);
extern void fn_80038028(void* obj, s16* values);
s32 fn_800346BC(s32 unused, void* obj, u32* args) {
    fn_8003872C(obj, args[0]);
    return 0;
}

s32 fn_800346EC(void) {
    return -1;
}

s32 fn_800346F4(void) {
    return 0;
}

s32 fn_800346FC(s32 unused, s32* obj, s32* args) {
    fn_80037FC8(obj, (s16*)(obj[0] + args[0]));
    return 0;
}

