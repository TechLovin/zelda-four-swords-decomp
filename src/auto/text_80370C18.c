// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80370C18 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x198 - 0x8];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
} UnkStruct_80370C18;

void fn_803703C8(UnkStruct_80370C18* self);
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
u8 fn_80388EEC(s32 playerIdx);

void fn_80370C18(UnkStruct_80370C18* self) {
    fn_803703C8(self);
    fn_8022FE80(0, self->unk_0x4, self->unk_0x198, 1, 0);
    if (fn_80388EEC(0)) {
        self->unk_0x240 = 30;
        self->unk_0x230 = 6;
        self->unk_0x23C = 0;
    }
}
