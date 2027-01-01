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
extern const f32 lbl_8053D6C4; // 1.0f

static inline void GXColor_set(GXColor* dst, GXColor src) {
    dst->r = src.r;
    dst->g = src.g;
    dst->b = src.b;
    dst->a = src.a;
}

void fn_80161F98(UnkActor* self, s32 colorType, s32 duration) {
    s32 i;

    if (self->mColorType != colorType) {
        if (self->mColorType < 0) {
            GXColor_set(&self->mColors[0], lbl_804661E0[colorType][0]);
            GXColor_set(&self->mColors[1], lbl_804661E0[colorType][1]);
            GXColor_set(&self->mColors[2], lbl_804661E0[colorType][2]);
        }
        self->mColorType = colorType;
        if (self->mFadeTimer < 0) {
            self->mFadeTimer = 0;
        } else {
            self->mFadeTimer = duration;
        }
    } else if (self->mFadeTimer > 0) {
        f32 ratio = lbl_8053D6C4 / self->mFadeTimer;
        f32 rest = lbl_8053D6C4 - ratio;

        for (i = 0; i < 3; i++) {
            self->mColors[i].r = self->mColors[i].r * rest + ratio * lbl_804661E0[self->mColorType][i].r;
            self->mColors[i].g = self->mColors[i].g * rest + ratio * lbl_804661E0[self->mColorType][i].g;
            self->mColors[i].b = self->mColors[i].b * rest + ratio * lbl_804661E0[self->mColorType][i].b;
            self->mColors[i].a = self->mColors[i].a * rest + ratio * lbl_804661E0[self->mColorType][i].a;
        }
        self->mFadeTimer--;
    }
}
