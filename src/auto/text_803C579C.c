// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803C579C {
    /* 0x000 */ u8 unk_0x000[0x80];
    /* 0x080 */ s32 unk_0x080;
    /* 0x084 */ s32 unk_0x084;
    /* 0x088 */ u8 unk_0x088[0x110 - 0x88];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
} UnkStruct_803C579C;

extern u8 lbl_8051C1A0[]; // the memory card manager

s32 fn_803B9BDC(void* self);
void fn_803BF004(UnkStruct_803C579C* self);

void fn_803C579C(UnkStruct_803C579C* self) {
    s32 result = fn_803B9BDC(lbl_8051C1A0);

    if (result == 2) {
        self->unk_0x084 = 0;
        self->unk_0x080 = 0x68;
        self->mPrevState = self->mState;
        self->mState = 0;
    } else if (result == 1) {
        fn_803BF004(self);
    }
}
