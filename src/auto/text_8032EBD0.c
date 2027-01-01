// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect2f {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect2f; // size 0x10

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkActor_8032EBD0 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34(); /* should the actor go away? */

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect2f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Rect2f unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 mKind; /* 1-6 */
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 mRadius;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 mAngle;
    /* 0x258 */ s32 mAngleSpeed;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u16 unk_0x268;
    /* 0x26C */ Vec3f unk_0x26C;
    /* 0x278 */ Vec3f mStartPos;
    /* 0x284 */ s32 unk_0x284;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_80541E40; /* 0.0f */
extern const f32 lbl_80541E44; /* 1.0f */
extern const f32 lbl_80541E50; /* 24.0f */
extern const f32 lbl_80541E54; /* 4.0f */
extern const f32 lbl_80541E80; /* 30.0f */
extern const f32 lbl_80541E84; /* 65535.0f */
extern const f32 lbl_80541E88; /* 1.99f */
extern const f32 lbl_80541E8C; /* -8.0f */
extern const f32 lbl_80541E90; /* 8.0f */
extern const f32 lbl_80541E94; /* -4.0f */

void fn_801F3668(UnkActor_8032EBD0* self);
void fn_8032EBD0(UnkActor_8032EBD0* self);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Rect2f_set(Rect2f* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541E44;
}

void fn_8032EBD0(UnkActor_8032EBD0* self) {
    self->mKind = (self->mParams >> 16) & 0xFF;
    self->unk_0x264 = self->mParams & 7;
    self->unk_0x284 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->mAngle = 0;
    self->mAngleSpeed = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x268 = 0;
    self->unk_0x108 = 10000;
    self->unk_0x25C = 0;
    self->unk_0x260 = -1;
    self->unk_0x098 = 0;
    self->mStartPos.x = self->mPos.x;
    self->mStartPos.y = self->mPos.y;
    self->mStartPos.z = self->mPos.z;
    self->mAngleSpeed = 100;
    self->unk_0x238 = lbl_80541E44;
    self->unk_0x23C = lbl_80541E40;
    if (self->unkVirtual_0x34()) {
        fn_801F3668(self);
        return;
    }

    self->mRadius = lbl_80541E80;
    self->mState = 0;
    self->mAngle = lbl_80541E84 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);

    switch (self->mKind) {
        case 1:
            self->mPos.z = lbl_80541E50;
            self->unk_0x098 = 2;
            self->unk_0x098 |= (s32)(lbl_80541E88 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
            break;
        case 2:
            self->mPos.z = lbl_80541E50;
            self->unk_0x098 |= (s32)(lbl_80541E88 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
            break;
        case 3:
            self->mAngleSpeed = -100;
            /* fallthrough */
        case 4:
            self->mPos.z = lbl_80541E50;
            self->mPos.x = self->mStartPos.x + self->mRadius * lbl_8052EBC0[(u16)self->mAngle >> 5].sin;
            self->mPos.y = self->mStartPos.y + self->mRadius * lbl_8052EBC0[(u16)self->mAngle >> 5].cos;
            break;
        case 6:
            self->mState = 4;
            break;
        case 5:
            self->mState = 3;
            break;
    }

    Vec3f_set(&self->unk_0x26C, lbl_80541E40, lbl_80541E40, lbl_80541E40);
    Vec3f_set(&self->mVelocity, lbl_80541E40, lbl_80541E40, lbl_80541E40);
    Rect2f_set(&self->unk_0x080, lbl_80541E8C, lbl_80541E8C, lbl_80541E90, lbl_80541E90);
    Rect2f_set(&self->unk_0x060, lbl_80541E94, lbl_80541E94, lbl_80541E54, lbl_80541E54);
}
