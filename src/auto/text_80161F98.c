// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x2EC];
    /* 0x2EC */ s32 mColorType;  // row of lbl_804661E0, negative: none yet
    /* 0x2F0 */ s32 mFadeTimer;  // frames until mColors reach that row
    /* 0x2F4 */ GXColor mColors[3];
} UnkActor;

extern const GXColor lbl_804661E0[][3];

static inline void GXColor_set(GXColor* dst, GXColor src) {
    dst->r = src.r;
    dst->g = src.g;
    dst->b = src.b;
    dst->a = src.a;
}
