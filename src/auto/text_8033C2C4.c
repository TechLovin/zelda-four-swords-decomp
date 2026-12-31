// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x44];
    /* 0x044 */ f32 unk_0x044;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
} UnkActor;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ u8 unk_0x0C;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80542170; /* 4.0f */

u8 fn_80230188(s32 player);

void fn_8033C2C4(UnkActor* self) {
    s32 i;

    self->unk_0x230 = 0;
    for (i = 0; i < 4; i++) {
        if (!fn_80230188(i)) {
            self->unk_0x11C = 0;
        } else {
            self->unk_0x044 = lbl_80542170;
        }
    }
    if (!(self->unk_0x090 & 1)) {
        lbl_8053AB10->unk_0x2C->unk_0x0C = 0xFF;
    }
}
