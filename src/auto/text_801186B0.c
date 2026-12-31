// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801186B0 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_801186B0;

void* fn_801F856C(void);
s32 fn_801F68E0(void* self);

BOOL fn_801186B0(UnkStruct_801186B0* self, s32 arg1) {
    if (fn_801F68E0(fn_801F856C()) != 0) {
        self->unk_0x0 = 1;
        self->unk_0x1 = 0;
        self->unk_0x2 = 0;
        self->unk_0x4 = arg1;
        self->unk_0x8 = 0;
        return TRUE;
    }
    return FALSE;
}
