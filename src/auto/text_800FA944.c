// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0xB0 - 0x70];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xD8 - 0xB4];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ u8 unk_0x0DC[0x108 - 0xDC];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ u8 unk_0x23C[0x255 - 0x23C];
    /* 0x255 */ u8 mHitCount;
    /* 0x256 */ u8 mHitTimer;
    /* 0x257 */ u8 unk_0x257[0x264 - 0x257];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ f32 mScale;
    /* 0x270 */ u8 unk_0x270[0x2AD - 0x270];
    /* 0x2AD */ u8 unk_0x2AD;
};

extern "C" {
extern const f32 lbl_8053BFAC; /* 0.0f */
extern const f32 lbl_8053BFF4; /* 5.0f */
extern const f32 lbl_8053C054; /* -26.0f */
extern const f32 lbl_8053C058;
extern const f32 lbl_8053C05C;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F37AC(UnkActor* self, s32 damage, const Vec3f* pos, s32 arg3, s32 type, s32 attacker);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void UnkRect_setScaled(UnkRect* self, f32 scale) {
    self->left = lbl_8053C054 * scale;
    self->top = lbl_8053C058 * scale;
    self->right = lbl_8053C05C * scale;
    self->bottom = lbl_8053BFAC;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800FA944(UnkActor* self) {
    if (self->unk_0x0B0 == 4 || self->unk_0x0B0 == 0x12) {
        return;
    }
    if (self->mHitTimer) {
        return;
    }
    if (self->unk_0x0D8 == 0) {
        self->mHitCount++;
        self->mHitTimer = 50;
        if (self->unk_0x268 == 0) {
            self->unk_0x268 = 1;
        }
        fn_801F37AC(self, 0, &self->mPos, 3, 0, -1);
        fn_801F0E34(self, 0x40005, 0);
        Vec3f velocity;
        Vec3f_set(&velocity, lbl_8053BFAC, lbl_8053BFAC, lbl_8053BFAC);
        Vec3f_copy(&self->mVelocity, &velocity);
    }
    if (self->unk_0x2AD) {
        if (self->mState != 9) {
            self->mState = 9;
            self->mFlags |= 1;
            self->mFlags &= ~4;
            self->mVelocity.x = lbl_8053BFAC;
            self->mVelocity.y = lbl_8053BFAC;
            self->mVelocity.z = lbl_8053BFF4;
            self->unk_0x268 = 0;
            self->unk_0x264 = 0;
            UnkRect_set(&self->mRect, lbl_8053C054 * self->mScale, lbl_8053C058 * self->mScale,
                        lbl_8053C05C * self->mScale, lbl_8053BFAC);
            fn_801F0E34(self, 0x40005, 0);
            if (self->unk_0x108 <= 10) {
                self->unkVirtual_0x24();
            }
        }
    } else if (self->mHitCount == 3) {
        self->unk_0x2AD = 1;
    }
}
#pragma cplusplus reset
