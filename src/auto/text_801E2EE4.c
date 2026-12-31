// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801E2EE4 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 pad_0x8[0x4];
    /* 0x00C */ f32 x;
    /* 0x010 */ f32 y;
    /* 0x014 */ u8 pad_0x14[0x184];
    /* 0x198 */ s32 unk_0x198;
} UnkStruct_801E2EE4;

extern const f32 lbl_8053F4D0;

void fn_802397B4(f32* rect, s32 arg1, s32 arg2);

static inline void Rect_set(f32* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect[0] = left;
    rect[1] = top;
    rect[2] = right;
    rect[3] = bottom;
}

void fn_801E2EE4(UnkStruct_801E2EE4* arg0) {
    f32 rect[4];

    Rect_set(rect, arg0->x - lbl_8053F4D0, arg0->y - lbl_8053F4D0, lbl_8053F4D0 + arg0->x, lbl_8053F4D0 + arg0->y);
    fn_802397B4(rect, arg0->unk_0x4, arg0->unk_0x198);
}
