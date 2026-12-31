// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove UnkPaneMove;

typedef struct UnkStruct_803C6690 {
    /* 0x000 */ u8 unk_0x000[0x38];
    /* 0x038 */ UnkPaneMove* unk_0x38[3];
    /* 0x044 */ UnkPaneMove* unk_0x44[3];
    /* 0x050 */ u8 unk_0x050[0x64 - 0x50];
    /* 0x064 */ f32 unk_0x64[3]; /* start offsets of the panes at 0x44 */
    /* 0x070 */ f32 unk_0x70[3]; /* start offsets of the panes at 0x38 */
    /* 0x07C */ u8 unk_0x07C[0xA4 - 0x7C];
    /* 0x0A4 */ s32 unk_0xA4;
    /* 0x0A8 */ u8 unk_0x0A8[0xD8 - 0xA8];
    /* 0x0D8 */ s16 mTimer;
    /* 0x0DA */ u8 unk_0x0DA[0x110 - 0xDA];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
} UnkStruct_803C6690;

typedef struct UnkStruct_8050DB0C {
    /* 0x000 */ u8 unk_0x000[0x1CC];
    /* 0x1CC */ s16 unk_0x1CC; /* frames before the panes move */
    /* 0x1CE */ s16 unk_0x1CE; /* frames the movement takes */
} UnkStruct_8050DB0C;

extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const f32 lbl_80543458; /* 0.0f */
extern const f32 lbl_80543478; /* 1.0f */

u8 fn_80402940(UnkPaneMove* self, s16 duration, u8 easing, f32 start, f32 end);
void fn_803BC6F0(UnkStruct_803C6690* self, s32 arg1, f32 ratio);

#pragma use_lmw_stmw on
void fn_803C6690(UnkStruct_803C6690* self) {
    s16 delay = lbl_8050DB0C.unk_0x1CC;
    s16 duration = lbl_8050DB0C.unk_0x1CE;
    s32 end = delay + duration;
    s32 i;

    self->mTimer++;
    if (self->mTimer > delay) {
        for (i = 0; i < 3; i++) {
            fn_80402940(self->unk_0x38[i], duration, 0, self->unk_0x70[i], lbl_80543458);
            fn_80402940(self->unk_0x44[i], duration, 0, self->unk_0x64[i], lbl_80543458);
        }
        fn_803BC6F0(self, self->unk_0xA4, lbl_80543478 - (f32)(self->mTimer - delay) / (f32)duration);
    }
    if (self->mTimer > end) {
        self->mPrevState = self->mState;
        self->mState = 5;
    }
}
#pragma use_lmw_stmw reset
