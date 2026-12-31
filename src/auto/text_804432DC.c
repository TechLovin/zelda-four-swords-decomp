// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkJ2DPane {
    /* 0x00 */ u8 unk_0x0[0xB0];
    /* 0xB0 */ u8 mVisible;
} UnkJ2DPane;

/* A layout pane and its movement (see fn_80402E08) and scaling (see fn_80402CE0). */
typedef struct UnkPane {
    /* 0x00 */ u8 unk_0x0[4];
    /* 0x04 */ UnkJ2DPane* mPane;
    /* 0x08 */ u8 unk_0x8[0x18 - 0x08];
    /* 0x18 */ f32 mWidth;
    /* 0x1C */ u8 unk_0x1C[4];
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ s16 unk_0x24;
} UnkPane;

typedef struct UnkStruct_804434B8 {
    /* 0x00 */ u8 unk_0x0[8];
    /* 0x08 */ UnkPane* mPane;
    /* 0x0C */ UnkPane* unk_0xC;
    /* 0x10 */ s16 mTimer;
    /* 0x12 */ s16 unk_0x12;
    /* 0x14 */ u8 mIndex;
    /* 0x15 */ u8 mState;
} UnkStruct_804434B8;

/* Final width and position of the pane, by index. */
static const f32 sWidths[7] = { 1034.0f, 1277.0f, 1277.0f, 1034.0f, 1216.0f, 1277.0f, 1034.0f };
static const s16 sOffsetsX[7] = { -138, -346, 22, -103, 303, 365, 56 };
static const s16 sOffsetsY[7] = { 29, -266, 235, -137, 10, -268, -130 };

extern const f32 lbl_80543D60; // 0.0f
extern const f32 lbl_80543D64; // 1.0f

static inline f32 getPaneWidth(const UnkPane* pane) {
    return pane->mWidth;
}

void fn_80402E08(UnkPane* self, f32 x, f32 y);
void fn_80402CE0(UnkPane* self, f32 scaleX, f32 scaleY);

static inline void scalePane(UnkPane* pane, f32 scale) {
    fn_80402CE0(pane, scale, scale);
}

s32 fn_804432DC(UnkStruct_804434B8* self, u8 index, s16 timer, s16 arg3) {
    if (index < 8 && self->mState == 3) {
        self->mIndex = index;
        self->mTimer = timer;
        self->unk_0x12 = arg3;
        if (index == 0) {
            self->mPane->unk_0x20 = 0;
            self->mPane->unk_0x22 = 0;
            self->mPane->unk_0x24 = 0;
            fn_80402E08(self->mPane, lbl_80543D60, lbl_80543D60);
            fn_80402CE0(self->mPane, lbl_80543D64, lbl_80543D64);
            self->mPane->mPane->mVisible = TRUE;
            self->unk_0xC->mPane->mVisible = FALSE;
            self->mState = 0;
        } else if (index == 7) {
            self->mPane->mPane->mVisible = FALSE;
            self->unk_0xC->mPane->mVisible = TRUE;
            self->mState = 2;
        } else {
            self->mPane->unk_0x20 = 0;
            self->mPane->unk_0x22 = 0;
            self->mPane->unk_0x24 = 0;
            fn_80402E08(self->mPane, sOffsetsX[self->mIndex], sOffsetsY[self->mIndex]);
            fn_80402CE0(self->mPane, sWidths[self->mIndex] / getPaneWidth(self->mPane),
                        sWidths[self->mIndex] / getPaneWidth(self->mPane));
            self->mPane->mPane->mVisible = TRUE;
            self->unk_0xC->mPane->mVisible = FALSE;
            self->mState = 2;
        }
    }
    return 0;
}
