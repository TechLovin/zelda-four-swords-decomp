// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkStruct_8043651C {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ UnkPaneMove* unk_0x08;
    /* 0x0C */ UnkPaneMove* unk_0x0C[2];
    /* 0x14 */ UnkPaneMove* unk_0x14;
    /* 0x18 */ UnkPaneMove* unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x18];
    /* 0x34 */ UnkPaneMove* unk_0x34;
    /* 0x38 */ UnkPaneMove* unk_0x38;
    /* 0x3C */ u8 unk_0x3C[0x8];
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x10];
    /* 0x58 */ s16 unk_0x58;
    /* 0x5A */ u8 unk_0x5A[0x11];
    /* 0x6B */ u8 unk_0x6B;
} UnkStruct_8043651C;

extern const f32 lbl_80543BD8;
extern const f32 lbl_80543BF0;
extern const f32 lbl_80543BF4;

u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

void fn_8043651C(UnkStruct_8043651C* self) {
    u8 isDone1 = FALSE;
    u8 isDone2 = FALSE;
    u8 isDone3 = FALSE;
    s32 i;

    self->unk_0x58++;
    if (self->unk_0x58 > 0) {
        isDone1 = fn_80402940(self->unk_0x08, 16, 0, lbl_80543BF0, lbl_80543BD8);
        for (i = 0; i < 2; i++) {
            fn_80402940(self->unk_0x0C[i], 16, 0, lbl_80543BF0 + self->unk_0x44, self->unk_0x44);
        }
        fn_80402940(self->unk_0x14, 16, 0, lbl_80543BF0, lbl_80543BD8);
        fn_80402940(self->unk_0x18, 16, 0, lbl_80543BF0, lbl_80543BD8);
    }
    if (self->unk_0x58 > 0) {
        isDone2 = fn_80402940(self->unk_0x34, 20, 0, lbl_80543BF4, lbl_80543BD8);
    }
    if (self->unk_0x58 > 10) {
        isDone3 = fn_80402940(self->unk_0x38, 22, 0, lbl_80543BF4, lbl_80543BD8);
    }
    if (isDone1 && isDone2 && isDone3) {
        self->unk_0x6B = 1;
    }
}
