/* Functions from 0x8030AAF4 to 0x8030ABFC, found by decomp-toolkit. */
#include "common.h"

/* object at lbl_8053AD30; the arrays hold one entry per player */
typedef struct UnkStruct_8030ABFC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x4[4];
    /* 0x14 */ s32 unk_0x14[4];
    /* 0x24 */ s32 unk_0x24[4];
    /* 0x34 */ s32 unk_0x34[4];
    /* 0x44 */ u8 unk_0x44[0x40];
    /* 0x84 */ s32 unk_0x84[4];
    /* 0x94 */ s32 unk_0x94[4];
    /* 0xA4 */ s32 unk_0xA4[4];
    /* 0xB4 */ s32 unk_0xB4[4];
    /* 0xC4 */ s32 unk_0xC4[4];
    /* 0xD4 */ u8 unk_0xD4[4];
    /* 0xD8 */ u8 unk_0xD8[4];
    /* 0xDC */ u8 unk_0xDC[4];
    /* 0xE0 */ u8 unk_0xE0[4];
    /* 0xE4 */ u8 unk_0xE4;
    /* 0xE5 */ u8 unk_0xE5;
} UnkStruct_8030ABFC;

extern u8 lbl_8053AD34[4];
extern u8 lbl_8053AD38[4];

s32 fn_8030AAF4(s32 player) {
    if (player == 0) {
        return 0;
    }
    if (player == 1) {
        return 1;
    }
    if (player == 2) {
        return 2;
    }
    if (player == 3) {
        return 3;
    }
    return -999;
}

void fn_8030AB38(UnkStruct_8030ABFC* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        self->unk_0x4[i] = 0;
        self->unk_0x14[i] = 0;
        self->unk_0x24[i] = 0;
        self->unk_0x34[i] = 0;
        self->unk_0x84[i] = 0;
        self->unk_0x94[i] = 0;
        self->unk_0xA4[i] = 0;
        lbl_8053AD38[i] = 0;
        lbl_8053AD34[i] = 0;
        self->unk_0xC4[i] = 0;
        self->unk_0xD4[i] = 3;
        self->unk_0xD8[i] = 0;
        self->unk_0xDC[i] = 0;
        self->unk_0xE0[i] = 0;
        self->unk_0xB4[i] = 0;
    }
    self->unk_0xE4 = 0;
    self->unk_0xE5 = 0;
}

