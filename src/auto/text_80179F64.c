// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mType; /* holds all the spawn parameters until fn_80179F64 unpacks them */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x2F8 - 0x9C];
    /* 0x2F8 */ s32 mState;
    /* 0x2FC */ s32 mPrevState;
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ s32 unk_0x304;
    /* 0x308 */ s32 unk_0x308;
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ s32 unk_0x324;
    /* 0x328 */ s32 unk_0x328;
    /* 0x32C */ s32 unk_0x32C;
    /* 0x330 */ s32 unk_0x330;
    /* 0x334 */ s32 unk_0x334;
    /* 0x338 */ s32 unk_0x338;
    /* 0x33C */ s32 unk_0x33C;
    /* 0x340 */ u16 mAngle;
    /* 0x344 */ f32 unk_0x344;
    /* 0x348 */ f32 mRadius;
    /* 0x34C */ Vec3f unk_0x34C;
    /* 0x358 */ Vec3f unk_0x358;
    /* 0x364 */ Vec3f unk_0x364;
    /* 0x370 */ Vec3f mVelocity;
} UnkActor_80179F64;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern Vec3f lbl_804C0EA0;
extern s32 lbl_8053AB68;
extern s32 lbl_80539F80;
extern s32 lbl_80539F84;
extern const f32 lbl_8053DC28; /* 0.0f */
extern const f32 lbl_8053DC64; /* -8.0f */
extern const f32 lbl_8053DC68;
extern const f32 lbl_8053DC6C;
extern const f32 lbl_8053DC70;
extern const f32 lbl_8053DC74;

u16 fn_801F6874(s32 direction); /* direction to angle */

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void zeroVec3f(Vec3f* vec) {
    vec->x = vec->y = vec->z = lbl_8053DC28;
}

static inline void copyVec3f(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80179F64(UnkActor_80179F64* self) {
    self->unk_0x60 = lbl_8053DC64;
    self->unk_0x64 = lbl_8053DC64;
    self->unk_0x68 = lbl_8053DC68;
    self->unk_0x6C = lbl_8053DC68;
    self->unk_0x80 = lbl_8053DC64;
    self->unk_0x84 = lbl_8053DC64;
    self->unk_0x88 = lbl_8053DC68;
    self->unk_0x8C = lbl_8053DC68;
    self->unk_0x328 = (self->mType >> 4) & 0xF;
    self->unk_0x32C = (self->mType >> 8) & 0xF;
    self->unk_0x330 = (self->mType >> 12) & 0xF;
    self->unk_0x334 = (self->mType >> 16) & 0xFF;
    self->mType &= 0xF;
    self->unk_0x338 = 0;
    self->unk_0x33C = 0;
    zeroVec3f(&lbl_804C0EA0);
    lbl_8053AB68 = -1;
    lbl_80539F80 = -1;
    lbl_80539F84 = -1;
    self->unk_0x30C = 0;
    self->unk_0x310 = 0;
    self->unk_0x314 = 0;
    self->unk_0x318 = 0;
    self->unk_0x31C = 0;
    self->unk_0x320 = 0;
    self->unk_0x300 = 0;
    self->unk_0x304 = 0;
    self->unk_0x308 = 0;
    self->unk_0x324 = 0;
    self->unk_0x344 = lbl_8053DC6C;
    zeroVec3f(&self->mVelocity);
    zeroVec3f(&self->unk_0x3C);
    copyVec3f(&self->unk_0x34C, &self->mPos);
    copyVec3f(&self->unk_0x358, &self->mPos);
    copyVec3f(&self->unk_0x364, &self->mPos);
    self->mRadius = lbl_8053DC70;
    self->unk_0x30C = 100;

    switch (self->mType) {
    case 0:
    case 4:
    case 8:
        self->mDirection = 3;
        break;
    case 1:
    case 5:
    case 9:
        self->mDirection = 2;
        break;
    case 2:
    case 6:
    case 10:
        self->mDirection = 1;
        break;
    case 3:
    case 7:
    case 11:
        self->mDirection = 0;
        break;
    }
    if (self->mType >= 4 && self->mType <= 7) {
        self->unk_0x30C = -100;
    }
    self->mAngle = fn_801F6874(self->mDirection);

    if (self->mType == 12) {
        self->mState = 2;
        self->mPrevState = self->mState;
    } else if (self->mType == 13) {
        self->mState = 4;
        self->mPrevState = self->mState;
    } else {
        if (self->mType >= 4 && self->mType <= 11) {
            self->mPos.x = self->mRadius * sinShort(self->mAngle) + self->unk_0x34C.x;
            self->mPos.y = self->mRadius * cosShort(self->mAngle) + self->unk_0x34C.y;
            self->mState = 1;
        } else {
            self->unk_0x300 = 300;
            self->mVelocity.x = lbl_8053DC74 * sinShort(self->mAngle);
            self->mVelocity.y = lbl_8053DC74 * cosShort(self->mAngle);
            self->mState = 0;
        }
        self->mPrevState = self->mState;
    }
}
