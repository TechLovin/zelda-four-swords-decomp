/* Functions from 0x801DB3F0 to 0x801DB51C, found by decomp-toolkit. */
#include "common.h"

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x24];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x48[0x200];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x68];
    /* 0x2B4 */ Vec2f unk_0x2B4;
    /* 0x2BC */ Vec2f unk_0x2BC;
    /* 0x2C4 */ u8 unk_0x2C4[0x10];
    /* 0x2D4 */ f32 unk_0x2D4;
    /* 0x2D8 */ u8 unk_0x2D8[0x4];
    /* 0x2DC */ s16 unk_0x2DC;
} UnkActor; // real size unknown

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F2E4; // 0.0f
extern const f32 lbl_8053F2E8;
extern const f32 lbl_8053F2EC;
extern const f32 lbl_8053F2F0;

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 cosShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].cos;
}

static inline f32 getCircleX(u16 angle, f32 radius) {
    return sinShort(angle) * radius;
}

static inline f32 getCircleY(u16 angle, f32 radius) {
    return cosShort(angle) * radius;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_801DB3F0(UnkActor* self) {
    if (lbl_8053F2E4 != self->unk_0x2B4.x) {
        if (self->mState == 0) {
            self->unk_0x2B4.x *= lbl_8053F2E8;
        } else {
            self->unk_0x2B4.x *= lbl_8053F2EC;
        }
        if (__fabsf(self->unk_0x2B4.x) < lbl_8053F2F0) {
            self->unk_0x2B4.x = lbl_8053F2E4;
        }
    }
    if (lbl_8053F2E4 != self->unk_0x2B4.y) {
        if (self->mState == 0) {
            self->unk_0x2B4.y *= lbl_8053F2E8;
        } else {
            self->unk_0x2B4.y *= lbl_8053F2EC;
        }
        if (__fabsf(self->unk_0x2B4.y) < lbl_8053F2F0) {
            self->unk_0x2B4.y = lbl_8053F2E4;
        }
    }
    if (self->mState == 0) {
        Vec3f_set(&self->mVelocity, self->unk_0x2B4.x, self->unk_0x2B4.y, lbl_8053F2E4);
    } else {
        f32 radius = self->unk_0x2D4;
        f32 cos = cosShort(self->unk_0x2DC);
        f32 sin = sinShort(self->unk_0x2DC);
        f32 offsetX = sin * radius;
        f32 offsetY = cos * radius;

        Vec3f_set(&self->mVelocity, self->unk_0x2BC.x + offsetX - self->mPos.x,
                  self->unk_0x2BC.y + offsetY - self->mPos.y, lbl_8053F2E4);
    }
}
