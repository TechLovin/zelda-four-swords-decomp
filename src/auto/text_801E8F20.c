// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ u32 unk_0x230;
} UnkActor;

extern const f32 lbl_8053F638;
extern const f32 lbl_8053F63C;

u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);

u8 fn_801E8F20(UnkActor* self) {
    u8 result = 0;

    if (self->unk_0x230 & 0x2000) {
        f32 left = self->unk_0x060;
        f32 top = self->unk_0x064;
        f32 right = self->unk_0x068;
        f32 bottom = self->unk_0x06C;

        self->unk_0x060 = lbl_8053F638;
        self->unk_0x064 = lbl_8053F638;
        self->unk_0x068 = lbl_8053F63C;
        self->unk_0x06C = lbl_8053F63C;
        result = fn_801F2B7C(self, 0, -1, 0x16);
        self->unk_0x060 = left;
        self->unk_0x064 = top;
        self->unk_0x068 = right;
        self->unk_0x06C = bottom;
    }
    return result;
}
