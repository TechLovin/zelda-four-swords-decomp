// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940) and fade (see fn_80402628). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x0[0x22];
    /* 0x22 */ s16 mFrame;
    /* 0x24 */ u8 unk_0x24[4];
    /* 0x28 */ u8 mAlpha;
} UnkPaneMove;

/* Same layout as UnkStruct_80444590 (text_80444590.c). */
typedef struct UnkStruct_804445E0 {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ UnkPaneMove* mPane;
    /* 0x0C */ UnkPaneMove* mFadePane;
    /* 0x10 */ u8 unk_0x10[0x3D];
    /* 0x4D */ u8 mState;
} UnkStruct_804445E0;

extern const f32 lbl_80543D80; // 26.0f
extern const f32 lbl_80543D84;

/* Fades the pane from start to end over duration frames; true once it is done. */
u8 fn_80402628(UnkPaneMove* self, s16 duration, u8 start, u8 end);
/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

void fn_804445E0(UnkStruct_804445E0* self) {
    fn_80402628(self->mFadePane, 16, 0, self->mFadePane->mAlpha);
    if (fn_80402940(self->mPane, 16, 0, lbl_80543D84, lbl_80543D80)) {
        self->mPane->mFrame = 0;
        self->mState = 1;
    }
}
