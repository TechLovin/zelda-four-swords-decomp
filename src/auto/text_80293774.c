// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3FC - 0x3B8];
    /* 0x03FC */ u8 mTimer;
    /* 0x03FD */ u8 unk_0x3FD;
    /* 0x03FE */ u8 unk_0x3FE[0xBEC - 0x3FE];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCB0 - 0xBF0];
    /* 0x0CB0 */ Vec3f unk_0xCB0;
    /* 0x0CBC */ u8 unk_0xCBC[0xCD4 - 0xCBC];
    /* 0x0CD4 */ Vec3f unk_0xCD4;
    /* 0x0CE0 */ u8 unk_0xCE0[0xCE4 - 0xCE0];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0xCF4 - 0xCE8];
    /* 0x0CF4 */ s32 mState;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_805405A8;
extern const f32 lbl_80540600;
extern const f32 lbl_80540614;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024EFA0(UnkPlayer* self, s32 arg1);
u8 fn_80251AEC(UnkPlayer* self, s32 state); /* requests a state change */
void fn_8030BD3C(void* arg0, s32 arg1);

static inline void Vec3f_copy(f32* dst, const f32* src) {
    f32 z = src[2];
    __vec2x32float__ xy = *(const __vec2x32float__*)src;

    dst[2] = z;
    *(__vec2x32float__*)dst = xy;
}

void fn_80293774(UnkPlayer* self) {
    if (self->mTimer == 60) {
        if (self->mState != 0x1D) {
            if (self->mLayer < 8) {
                Vec3f pos;

                pos.x = self->mPos.x;
                pos.y = self->mPos.y;
                pos.z = self->mPos.z;
                pos.y += lbl_80540614;
                pos.z += lbl_805405A8;
                fn_8013CC50(self->mLayer, &pos, 0x17D, 1, 0, NULL, NULL, 1, lbl_80540600);
            } else if (self->mLayer >= 8 && self->unk_0xCE4 < 8) {
                fn_8024EFA0(self, 0);
            }
        }
        self->unk_0x3FD = 0;
    } else if (self->mTimer >= 118) {
        if (self->mLayer < 8) {
            Vec3f_copy(&self->unk_0xCB0.x, &self->mPos.x);
        }
        self->unk_0x124D = 0;
        if (fn_80251AEC(self, 0x21)) {
            self->mLayer = self->unk_0xCE4;
            Vec3f_copy(&self->mPos.x, &self->unk_0xCD4.x);
            fn_8030BD3C(self->unk_0xBEC, self->unk_0x4);
        }
    }
    self->mTimer++;
}
