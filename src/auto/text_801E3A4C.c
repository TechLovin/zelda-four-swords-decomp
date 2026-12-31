// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x008[0x58];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0xA4];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x118];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

extern const f32 lbl_8053F530;

u8 fn_801CD2F8(s32 index);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);

static inline u8 isActiveState(UnkActor* self) {
    u8 result = TRUE;

    switch (self->unk_0x248) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            result = FALSE;
            break;
    }
    return result;
}

u8 fn_801E3A4C(UnkActor* self) {
    u8 result = 0;

    if (isActiveState(self) && (self->unk_0x230 & 0x2000) && fn_801CD2F8(self->unk_0x4) &&
        self->unk_0x68 - self->unk_0x60 > lbl_8053F530 && self->unk_0x6C - self->unk_0x64 > lbl_8053F530) {
        result = fn_801F2B7C(self, self->unk_0x114, -1, 1);
    }
    return result;
}
