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
    /* 0x70 */ u8 unk_0x70[0x114 - 0x70];
    /* 0x114 */ s32 unk_0x114;
} UnkActor;

extern const f32 lbl_8053EFC4;

u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);

u8 fn_801CE928(UnkActor* self) {
    u8 result = 0;

    if (self->unk_0x68 - self->unk_0x60 > lbl_8053EFC4 && self->unk_0x6C - self->unk_0x64 > lbl_8053EFC4) {
        result = fn_801F2B7C(self, self->unk_0x114, -1, 1);
    }
    return result;
}
