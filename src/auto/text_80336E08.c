// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x90 - 0x30];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11F - 0x94];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234[3];
    /* 0x240 */ s32 unk_0x240[3];
    /* 0x24C */ s32 mPlayer;
    /* 0x250 */ s32 mOtherPlayer;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ u8 unk_0x280;
    /* 0x281 */ u8 unk_0x281[4];
    /* 0x285 */ u8 mAllReady; /* every player of the group passes fn_802300EC */
    /* 0x286 */ u8 unk_0x286[0x294 - 0x286];
    /* 0x294 */ Vec3f unk_0x294;
    /* 0x2A0 */ s32 unk_0x2A0[4];
    /* 0x2B0 */ s32 unk_0x2B0[4];
} UnkActor;

extern const f32 lbl_80542048; /* 0.0f */

s32 fn_8022CAF8(s32 player);
u8 fn_8022E438(s32 index, s32 otherIndex); /* are two players in the same group */
u8 fn_8022F478(s32 player);
u8 fn_802300EC(s32 player);
s32 fn_80230AD4(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma push
#pragma peephole off
#pragma scheduling off
void fn_80336E08(UnkActor* self) {
    s32 i;

    self->mPlayer = self->mParams & 3;
    self->mOtherPlayer = (self->mParams >> 2) & 3;
    self->unk_0x254 = 1;
    Vec3f_copy(&self->mPos, fn_8023E724(self->mPlayer));
    Vec3f_copy(&self->unk_0x024, &self->mPos);
    self->mLayer = fn_8023DE58(self->mPlayer);

    for (i = 0; i < 4; i++) {
        self->unk_0x2A0[i] = 0;
        self->unk_0x2B0[i] = 0;
        self->unk_0x281[i] = 1;
    }
    self->unk_0x240[0] = 0;
    self->unk_0x240[1] = 0;
    self->unk_0x240[2] = 0;
    self->unk_0x234[0] = 0;
    self->unk_0x234[1] = 0;
    self->unk_0x234[2] = 0;

    self->mAllReady = TRUE;
    for (i = 0; i < 4; i++) {
        if ((i == self->mPlayer || i == self->mOtherPlayer ||
             (fn_8022E438(i, self->mPlayer) == TRUE && (fn_8022CAF8(i) != 4 || !fn_8022F478(i)))) &&
            !fn_802300EC(i)) {
            self->mAllReady = FALSE;
            break;
        }
    }
    if (self->mAllReady == TRUE) {
        for (i = 0; i < 4; i++) {
            if (i == self->mPlayer || i == self->mOtherPlayer ||
                (fn_8022E438(i, self->mPlayer) == TRUE && (fn_8022CAF8(i) != 4 || !fn_8022F478(i)))) {
                fn_80230AD4(i);
            }
        }
    }

    self->unk_0x258 = 0;
    self->unk_0x27C = lbl_80542048;
    self->unk_0x280 = 0;
    self->unk_0x260 = 0;
    self->unk_0x268 = 0;
    self->unk_0x26C = 0;
    self->unk_0x270 = 0;
    self->unk_0x274 = 0;
    self->unk_0x264 = 0;
    self->unk_0x278 = 0;
    self->unk_0x294.x = self->unk_0x294.y = self->unk_0x294.z = lbl_80542048;
    self->unk_0x11F = 1;
    self->unk_0x230 = 0;
}

