/* Functions from 0x801FF630 to 0x801FF674, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkRect {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkRect;

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x60];
    /* 0x60 */ UnkRect unk_0x60;
    /* 0x70 */ UnkRect unk_0x70;
} UnkActor;

void fn_801FF630(UnkActor* __restrict self, const UnkRect* __restrict rect) {
    self->unk_0x70 = *rect;
}

s32 fn_801FF654(s32 arg0) {
    return arg0 + 0x60;
}

s32 fn_801FF65C(s32 arg0) {
    return arg0 + 0x70;
}

void fn_801FF664(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x110) = arg1;
}

void fn_801FF66C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x170) = arg1;
}

