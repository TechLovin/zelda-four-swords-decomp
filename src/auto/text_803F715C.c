// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkStruct_803F715C {
    /* 0x000 */ u8 unk_0x0[0x60];
    /* 0x060 */ UnkPaneMove* unk_0x60;
    /* 0x064 */ UnkPaneMove* unk_0x64[4];
    /* 0x074 */ UnkPaneMove* unk_0x74;
    /* 0x078 */ u8 unk_0x78[0x1AC - 0x78];
    /* 0x1AC */ s32 unk_0x1AC;
    /* 0x1B0 */ u8 unk_0x1B0[0x1C4 - 0x1B0];
    /* 0x1C4 */ s32 mState;
    /* 0x1C8 */ s32 mPrevState;
    /* 0x1CC */ u8 unk_0x1CC[0x24C - 0x1CC];
    /* 0x24C */ s16 mTimer;
} UnkStruct_803F715C;

extern const f32 lbl_8054372C;
extern const f32 lbl_80543754;
extern const f32 lbl_80543758;

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

void fn_803F715C(UnkStruct_803F715C* self) {
    u8 arrived0 = FALSE;
    u8 arrived1 = FALSE;
    u8 arrived2 = FALSE;
    s32 i;

    self->mTimer++;

    if (self->mTimer > 0) {
        arrived0 = fn_80402940(self->unk_0x60, 22, 0, lbl_80543754, lbl_8054372C);
    }

    if (self->mTimer > 16) {
        arrived1 = fn_80402940(self->unk_0x74, 24, 0, lbl_80543754, lbl_8054372C);
    }

    for (i = 0; i < 4; i++) {
        if (i <= self->unk_0x1AC + 1 && self->mTimer > i * 5 + 4) {
            arrived2 = fn_80402940(self->unk_0x64[i], 18, 0, lbl_80543758, lbl_8054372C);
        }
    }

    if (arrived0 && arrived1 && arrived2) {
        self->mPrevState = self->mState;
        self->mState = 11;
    }
}
