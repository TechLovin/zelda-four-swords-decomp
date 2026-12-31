// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x0[0x22];
    /* 0x22 */ s16 mFrame;
} UnkPaneMove;

/* Same layout as UnkStruct_80443D5C (text_80443D5C.c). */
typedef struct UnkStruct_80444590 {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ UnkPaneMove* mPane;
    /* 0x0C */ u8 unk_0xC[0x41];
    /* 0x4D */ u8 mState;
} UnkStruct_80444590;

extern const f32 lbl_80543D78; // 0.0f
extern const f32 lbl_80543D80; // 26.0f

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

void fn_80444590(UnkStruct_80444590* self) {
    if (fn_80402940(self->mPane, 5, 0, lbl_80543D80, lbl_80543D78)) {
        self->mState = 2;
    }
}
