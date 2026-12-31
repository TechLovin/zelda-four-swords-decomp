// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x0[0x22];
    /* 0x22 */ s16 mFrame;
} UnkPaneMove;

typedef struct UnkStruct_80443D5C {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ UnkPaneMove* mPane;
    /* 0x0C */ u8 unk_0xC[0x41];
    /* 0x4D */ u8 mState;
} UnkStruct_80443D5C;

extern const f32 lbl_80543D78; // 0.0f
extern const f32 lbl_80543D7C; // 480.0f

/* Moves the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);

void fn_80443D5C(UnkStruct_80443D5C* self) {
    if (fn_80402940(self->mPane, 10, 0, lbl_80543D78, lbl_80543D7C)) {
        self->mState = 4;
    }
}
