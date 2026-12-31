// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x1C0];
    /* 0x230 */ u32 unk_0x230; /* flags */
} UnkActor;

extern const f32 lbl_8053ED34;

u8 fn_801F2FAC(UnkActor* self);

u8 fn_801BF9EC(UnkActor* self) {
    u8 result = 0;

    if (!(self->unk_0x230 & 0x4000) && self->unk_0x68 - self->unk_0x60 > lbl_8053ED34 &&
        self->unk_0x6C - self->unk_0x64 > lbl_8053ED34) {
        result = fn_801F2FAC(self);
    }
    return result;
}
