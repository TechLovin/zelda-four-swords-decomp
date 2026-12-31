/* Functions from 0x80033730 to 0x800355BC, found by decomp-toolkit. */
#include "common.h"

extern void fn_8003872C(void* obj, u16 value);
extern void fn_80037FC8(void* obj, s16* values);
extern void fn_80038028(void* obj, s16* values);
extern void* fn_80036CA8(void* track, u32 index);
extern void fn_800367D8(void* track, u32 base, u32 offset);
extern void fn_8003688C(void* track);
extern void fn_80036BD4(void* track, u32 index);
extern u8 fn_800360E8(void* obj);
s32 fn_80033BAC(s32 unused, u32* obj, u32* args) {
    u32 offset = args[1];
    void* child = fn_80036CA8(obj, args[0]);

    if (child == NULL) {
        return 0;
    }
    fn_800367D8(child, obj[0], offset);
    fn_8003688C(child);
    return 0;
}

s32 fn_80033C1C(s32 unused, void* obj, u32* args) {
    fn_80036BD4(obj, args[0]);
    return 0;
}

s32 fn_80033D80(s32 unused, void* obj) {
    return fn_800360E8(obj) ? 0 : 0;
}

s32 fn_80033EC8(s32 unused, s32* obj, s32* args) {
    obj[1] = obj[0] + args[0];
    return 0;
}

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

s32 fn_80034730(s32 unused, void* obj, s32* args) {
    s16 values[4];

    values[0] = args[0];
    values[1] = args[1];
    values[2] = args[2];
    values[3] = args[3];
    fn_80038028(obj, values);
    return 0;
}

