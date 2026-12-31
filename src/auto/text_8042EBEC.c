// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940) and fade (see fn_80402628). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x00[0x28];
    /* 0x28 */ u8 mAlpha;
} UnkPaneMove;

/* See fn_8042EB24, which resets it. */
typedef struct UnkStruct_8042EBEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ UnkPaneMove* unk_0x08;
    /* 0x0C */ UnkPaneMove* unk_0x0C;
    /* 0x10 */ u16 unk_0x10;
    /* 0x12 */ u8 unk_0x12;
} UnkStruct_8042EBEC;

extern const f32 lbl_80543AF8; /* 0.0f */
extern const f32 lbl_80543AFC; /* -480.0f */

/* Fades the pane from start to end over duration frames; true once it is done. */
u8 fn_80402628(UnkPaneMove* self, s16 duration, u8 start, u8 end);
/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

BOOL fn_8042EBEC(UnkStruct_8042EBEC* self) {
    if (self->unk_0x12 != 0) {
        u8 arrived = fn_80402940(self->unk_0x08, 10, 0, lbl_80543AF8, lbl_80543AFC);
        fn_80402628(self->unk_0x0C, 10, self->unk_0x0C->mAlpha, 0);
        if (!arrived) {
            return FALSE;
        }
        self->unk_0x10 = 0;
        self->unk_0x12 = 0;
    }
    return TRUE;
}
