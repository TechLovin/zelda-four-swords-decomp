/* Functions from 0x800A68D4 to 0x800BB5F0, found by decomp-toolkit. */
#include "common.h"

/* JSystem's J2D code, written in C: the class layouts below are its members. */
typedef struct J2DTevBlock16 {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u16 mTexNo[8];
    /* 0x14 */ u16 mFontNo;
} J2DTevBlock16;

s32 fn_800A717C(void) {
    return 0;
}

s32 fn_800A7184(void) {
    return 0;
}

void fn_800A7338(void) {

}

void fn_800AE0F4(void) {

}

void fn_800AE0F8(void) {

}

void fn_800AE0FC(void) {

}

void fn_800AE100(void) {

}

s32 fn_800AE104(void) {
    return 0;
}

void fn_800AE10C(void) {

}

s32 fn_800AE110(void) {
    return 0;
}

void fn_800AE118(void) {

}

s32 fn_800AE11C(void) {
    return 0;
}

u32 fn_800AE16C(void) {
    return 'TV16';
}

void fn_800AE180(J2DTevBlock16* self, u32 index, u16 texNo) {
    self->mTexNo[index] = texNo;
}

u16 fn_800AE190(J2DTevBlock16* self, u32 index) {
    return self->mTexNo[index];
}

void fn_800AE1A0(J2DTevBlock16* self, u16 fontNo) {
    self->mFontNo = fontNo;
}

void fn_800AED20(void) {

}

void fn_800AEE94(void) {

}

void fn_800AEE98(void) {

}

void fn_800AEE9C(void) {

}

void fn_800AEEA0(void) {

}

void fn_800AEEA4(void) {

}

s32 fn_800AEEA8(void) {
    return 0;
}

s32 fn_800AEEB0(void) {
    return 0;
}

void fn_800AEEB8(void) {

}

void fn_800AEEBC(void) {

}

void fn_800AEEC0(void) {

}

void fn_800AEEC4(void) {

}

s32 fn_800AEEC8(void) {
    return 0;
}

s32 fn_800AEED0(void) {
    return 0;
}

s32 fn_800AEED8(void) {
    return 0;
}

s32 fn_800AEEE0(void) {
    return 0;
}

s32 fn_800AEEE8(void) {
    return 0;
}

s32 fn_800AEEF0(void) {
    return 0;
}

s32 fn_800AEEF8(void) {
    return 0;
}

s32 fn_800AEF00(void) {
    return 0;
}

s32 fn_800AEF08(void) {
    return 0;
}

s32 fn_800AEF10(void) {
    return 0;
}

void fn_800AEF18(void) {

}

void fn_800B00DC(void) {

}

void fn_800B00E0(void) {

}

void fn_800B7960(void) {

}

void fn_800BB5EC(void) {

}

