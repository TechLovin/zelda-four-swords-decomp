// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0x60];
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ f32 unk_0x6C;
} UnkActor;

extern const f32 lbl_8053EFC4;

u8 fn_801F2FAC(UnkActor* self);

u8 fn_801CEB78(UnkActor* self) {
    u8 result = 0;

    if (self->unk_0x68 - self->unk_0x60 > lbl_8053EFC4 && self->unk_0x6C - self->unk_0x64 > lbl_8053EFC4) {
        result = fn_801F2FAC(self);
    }
    return result;
}
