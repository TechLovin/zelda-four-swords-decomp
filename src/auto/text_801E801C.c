// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_804CA358 UnkStruct_804CA358;

typedef struct UnkStruct_801E801C {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ f32 unk_0xC[3]; /* position */
    /* 0x018 */ u8 unk_0x18[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x3BC - 0x24C];
    /* 0x3BC */ s16 unk_0x3BC;
} UnkStruct_801E801C;

UnkStruct_804CA358* fn_801E9AFC(void);
void fn_801EA108(UnkStruct_804CA358* self, f32* pos, s16 angle, f32 z);

extern f32 lbl_8053AC48;
extern s8 lbl_8053AC4C;
extern const f32 lbl_8053F5F8; /* -256.0f */

#pragma exceptions on
void fn_801E801C(UnkStruct_801E801C* self) {
    if (!lbl_8053AC4C) {
        lbl_8053AC4C = 1;
        lbl_8053AC48 = lbl_8053F5F8;
    }
    if (self->unk_0x248 == 0) {
        fn_801EA108(fn_801E9AFC(), self->unk_0xC, self->unk_0x3BC, lbl_8053AC48);
    }
}
#pragma exceptions reset
