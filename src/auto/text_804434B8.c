// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940) and scaling (see fn_8040271C). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ f32 mWidth;
} UnkPaneMove;

typedef struct UnkStruct_804434B8 {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ UnkPaneMove* mPane;
    /* 0x0C */ u8 unk_0xC[4];
    /* 0x10 */ s16 mTimer;
    /* 0x12 */ u8 unk_0x12[2];
    /* 0x14 */ u8 mIndex;
    /* 0x15 */ u8 mState;
} UnkStruct_804434B8;

/* Final width and position of the pane, by index. */
static const f32 sWidths[7] = { 1034.0f, 1277.0f, 1277.0f, 1034.0f, 1216.0f, 1277.0f, 1034.0f };
static const s16 sOffsetsX[7] = { -138, -346, 22, -103, 303, 365, 56 };
static const s16 sOffsetsY[7] = { 29, -266, 235, -137, 10, -268, -130 };

extern const f32 lbl_80543D60; // 0.0f
extern const f32 lbl_80543D64; // 1.0f

static inline f32 getPaneWidth(const UnkPaneMove* pane) {
    return pane->mWidth;
}

/* Move the pane from start to end over duration frames; true once it has arrived. */
u8 fn_80402B10(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
/* Scales the pane from start to end over duration frames; true once it is done. */
u8 fn_8040271C(UnkPaneMove* self, s16 duration, f32 start, f32 end);

void fn_804434B8(UnkStruct_804434B8* self) {
    f32 width;

    self->mTimer++;
    fn_80402B10(self->mPane, 30, 0, lbl_80543D60, sOffsetsX[self->mIndex]);
    fn_80402940(self->mPane, 30, 0, lbl_80543D60, sOffsetsY[self->mIndex]);
    width = self->mPane->mWidth;
    fn_8040271C(self->mPane, 30, lbl_80543D64, sWidths[self->mIndex] / width);
    if (self->mTimer >= 30) {
        self->mState = 2;
    }
}
