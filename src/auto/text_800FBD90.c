// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

#pragma cplusplus on
/* same actor as in text_800FCF80.c */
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

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u8 unk_0x090[0xB0 - 0x90];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xD8 - 0xB4];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ s32 unk_0x0DC;
    /* 0x0E0 */ u8 unk_0x0E0[0x108 - 0xE0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* frames left in the current state */
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ u8 unk_0x23C[0x256 - 0x23C];
    /* 0x256 */ u8 mHitTimer;
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ u8 unk_0x258[0x264 - 0x258];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ f32 mScale;
    /* 0x270 */ u8 unk_0x270[0x278 - 0x270];
    /* 0x278 */ u8 mAnimFrame;
};

extern "C" {
extern const f32 lbl_8053BFAC; /* 0.0f */
extern const f32 lbl_8053BFC4;
extern const f32 lbl_8053BFF0; /* 2.0f */
extern const f32 lbl_8053BFF4; /* 5.0f */
extern const f32 lbl_8053BFFC; /* 10.0f */
extern const f32 lbl_8053C054; /* -26.0f */
extern const f32 lbl_8053C058; /* -50.0f */
extern const f32 lbl_8053C05C; /* 26.0f */
extern const f32 lbl_8053C07C; /* 480.0f */
extern const f32 lbl_8053C08C; /* 1.4f */

void fn_800FA1A4(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
u8 fn_801F2FAC(UnkActor* self);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
void fn_800FBD90(UnkActor* self);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline f32 Vec3f_dot(const Vec3f* a, const Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* mirrors the vector at a wall with the given normal */
static inline void Vec3f_reflect(Vec3f* self, const Vec3f* normal) {
    f32 scale = lbl_8053BFF0 * Vec3f_dot(self, normal);

    self->x -= scale * normal->x;
    self->y -= scale * normal->y;
    self->z -= scale * normal->z;
}

static inline void UnkRect_setScaled(UnkRect* self, f32 scale) {
    self->left = lbl_8053C054 * scale;
    self->top = lbl_8053C058 * scale;
    self->right = lbl_8053C05C * scale;
    self->bottom = lbl_8053BFAC;
}
#pragma cplusplus reset

#pragma cplusplus on
void fn_800FBD90(UnkActor* self) {
    Vec3f normal;

    if (self->mHitTimer != 0) {
        self->mHitTimer--;
    }
    if (self->mAnimFrame == 3 || self->mAnimFrame == 6) {
        self->unk_0x0B0 = 0x10;
    } else {
        self->unk_0x0B0 = 4;
    }
    fn_800FA1A4(self);
    self->unk_0x234--;
    if (self->unk_0x234 >= 0) {
        UnkRect_setScaled(&self->unk_0x060, lbl_8053C08C * self->mScale);
        return;
    }

    self->mFlags &= ~0x10;
    f32 scale = self->mScale;
    f32 left = lbl_8053C054 * scale;
    f32 top = lbl_8053C058 * scale;
    f32 right = lbl_8053C05C * scale;
    self->unk_0x060.left = left;
    self->unk_0x060.top = top;
    self->unk_0x060.right = right;
    self->unk_0x060.bottom = lbl_8053BFAC;
    self->unk_0x080.left = left;
    self->unk_0x080.top = top;
    self->unk_0x080.right = right;
    self->unk_0x080.bottom = lbl_8053BFAC;

    if (fn_801F2FAC(self)) {
        self->unk_0x0D8 = 10;
        self->unk_0x0DC = 10;
        self->mState = 9;
        self->mFlags |= 1;
        self->mFlags &= ~4;
        Vec3f_set(&self->mVelocity, lbl_8053BFAC, lbl_8053BFAC, lbl_8053BFF4);
        self->unk_0x268 = 0;
        self->unk_0x264 = 0;
        UnkRect_setScaled(&self->unk_0x060, self->mScale);
        fn_801F0E34(self, 0x40005, 0);
        if (self->unk_0x108 <= 10) {
            self->unkVirtual_0x24();
        }
        return;
    }

    fn_801F3D94(self, 1);
    if (self->unk_0x264 != 0) {
        if (self->unk_0x268 != 0) {
            self->unk_0x268 += 0x2000;
            if (self->unk_0x268 > 0x10000) {
                self->unk_0x268 = 0;
            }
        }
        self->unk_0x264++;
        if (self->unk_0x264 == 280) {
            self->unk_0x264 = 0;
            self->mFlags |= 1;
            self->mFlags |= 4;
            self->unk_0x0B0 = 4;
            self->mVelocity.x = lbl_8053BFAC;
            self->mVelocity.y = lbl_8053BFAC;
            self->mVelocity.z = lbl_8053BFFC;
            self->mState = 6;
            self->unk_0x268 = 1;
            self->unk_0x264 = 0;
            if (!(self->mFlags & 8)) {
                if (self->unk_0x108 / lbl_8053C07C < lbl_8053BFC4) {
                    self->unk_0x257 = 3;
                } else {
                    self->unk_0x257 = 2;
                }
            }
            fn_801F0E34(self, 0x4002B, 0);
        }
        return;
    }

    Vec3f_add(&self->mPos, &self->mVelocity);
    fn_801F0E34(self, 0x4002E, 0);
    if (fn_801F2618(self, &normal, 0)) {
        /* bounce off the wall */
        f32 scale = 2.0f * (self->mVelocity.x * normal.x + self->mVelocity.y * normal.y + self->mVelocity.z * normal.z);
        self->mVelocity.x -= scale * normal.x;
        self->mVelocity.y -= scale * normal.y;
        self->mVelocity.z -= scale * normal.z;
        fn_801F0E34(self, 0x4002D, 0);
    }
}
#pragma cplusplus reset
