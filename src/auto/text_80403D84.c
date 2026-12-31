// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkStruct_80403D84 {
    /* 0x000 */ u8 unk_0x0[0x240];
    /* 0x240 */ UnkPaneMove* mPanes[12];
    /* 0x270 */ u8 unk_0x270[0x3E9];
    /* 0x659 */ u8 unk_0x659;
    /* 0x65A */ u8 unk_0x65A;
} UnkStruct_80403D84;

extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438B8;

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

void fn_80403D84(UnkStruct_80403D84* self) {
    s32 i;
    u8 arrived = fn_80402940(self->mPanes[0], 11, 0, lbl_80543898, lbl_805438B8);

    for (i = 1; i < 12; i++) {
        fn_80402940(self->mPanes[i], 11, 0, lbl_80543898, lbl_805438B8);
    }

    if (arrived) {
        self->unk_0x65A = 0;
        self->unk_0x659 = 0;
    }
}
