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
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0xB4 - 0x80];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

typedef struct UnkActor_8031B994 {
    /* 0x000 */ void* vtable;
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
    /* 0x094 */ u16 mKind; /* 0-8 */
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x174 - 0x10C];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ u8 unk_0x178[0x17C - 0x178];
    /* 0x17C */ u8 unk_0x17C;
    /* 0x180 */ s32 unk_0x180;
    /* 0x184 */ u8 unk_0x184[0x230 - 0x184];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mPrevState;
    /* 0x238 */ f32 mRadius;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ f32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 mAngle;
    /* 0x268 */ s32 mAngleSpeed;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ u8 unk_0x280;
    /* 0x281 */ u8 unk_0x281;
    /* 0x282 */ u8 unk_0x282;
    /* 0x283 */ u8 unk_0x283;
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285;
    /* 0x286 */ u8 unk_0x286;
    /* 0x288 */ u16 unk_0x288;
    /* 0x28C */ Vec3f unk_0x28C;
    /* 0x298 */ Vec3f mStartPos;
    /* 0x2A4 */ Vec3f unk_0x2A4;
    /* 0x2B0 */ Vec3f unk_0x2B0;
} UnkActor_8031B994;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_80541920; /* 0.0f */
extern const f32 lbl_80541938; /* 4.0f */
extern const f32 lbl_80541948; /* 1.0f */
extern const f32 lbl_80541958; /* 16.0f */
extern const f32 lbl_80541980; /* 24.0f */
extern const f32 lbl_80541988; /* 30.0f */
extern const f32 lbl_8054198C; /* 65536.0f */
extern const f32 lbl_80541990; /* 65535.0f */
extern const f32 lbl_80541994; /* 8.0f */
extern const f32 lbl_80541998; /* 1.99f */
extern const f32 lbl_8054199C; /* -7.0f */
extern const f32 lbl_805419A0; /* -4.0f */
extern const f32 lbl_805419A4; /* 7.0f */
extern const f32 lbl_805419A8; /* -23.0f */
extern const f32 lbl_805419AC; /* -8.0f */
extern const f32 lbl_805419B0; /* -32.0f */

UnkScene* fn_802D6A9C(void);
void fn_801F3668(UnkActor_8031B994* self);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_zero(Vec3f* self) {
    self->x = self->y = self->z = 0.0f;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

/* random number in [0, max) */
static inline f32 UnkStruct_8053AAF8_getRandomMax(UnkStruct_8053AAF8* self, f32 max) {
    f32 random = UnkStruct_8053AAF8_getRandomF(self);
    return max * random;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

void fn_8031B994(UnkActor_8031B994* self) {
    self->mKind = (self->mParams >> 16) & 0xFF;
    self->unk_0x270 = self->mParams & 7;
    self->unk_0x274 = (self->mParams >> 12) & 1;
    self->unk_0x284 = (self->mParams & 0x4000) != 0;
    self->unk_0x286 = (self->mParams & 0x400) != 0;
    self->unk_0x282 = (self->mParams & 0x2000000) != 0;
    self->unk_0x283 = (self->mParams & 0x4000000) != 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->mAngle = 0;
    self->mAngleSpeed = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x288 = 0;
    self->unk_0x108 = 10000;
    self->unk_0x26C = -1;
    self->unk_0x098 = 0;
    self->mStartPos.x = self->mPos.x;
    self->mStartPos.y = self->mPos.y;
    self->mStartPos.z = self->mPos.z;
    Vec3f_zero(&self->unk_0x2A4);
    self->mAngleSpeed = 100;
    self->unk_0x278 = 0;
    self->unk_0x23C = 1.0f;
    self->unk_0x240 = 0.0f;
    self->unk_0x244 = 0.0f;
    self->unk_0x248 = 0.0f;
    self->unk_0x280 = 0;
    self->unk_0x281 = (self->mParams & 0x1000000) != 0;
    self->unk_0x285 = (self->mParams & 0x100) != 0;
    self->mRadius = 30.0f;
    Vec3f_zero(&self->unk_0x2B0);
    self->unk_0x27C = 65536.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->mState = 0;
    self->mPrevState = self->mState;
    self->mAngle = 65535.0f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->mPos.z = 24.0f;
    if (self->unk_0x274 != 0) {
        self->mPos.z = 8.0f;
        self->unk_0x0B0 = 0x20000;
    }
    if (UnkScene_getUnk131DF(fn_802D6A9C(), self->mLayer) != 0) {
        self->mPos.y -= self->mPos.z;
        self->mPos.z = 0.0f;
        self->unk_0x0B0 = 0x20000;
    }

    switch (self->mKind) {
        case 0:
            self->unk_0x17C = 0;
            self->unk_0x174 = 50;
            break;
        case 1:
        case 6:
            self->unk_0x098 = 2;
            self->unk_0x098 |= (s32)(1.99f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
            break;
        case 2:
        case 7:
            self->unk_0x098 |= (s32)(1.99f * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8));
            break;
        case 3:
            self->mAngleSpeed = -100;
            /* fallthrough */
        case 4:
            self->mPos.x = self->mStartPos.x + self->mRadius * lbl_8052EBC0[(u16)self->mAngle >> 5].sin;
            self->mPos.y = self->mStartPos.y + self->mRadius * lbl_8052EBC0[(u16)self->mAngle >> 5].cos;
            break;
        case 5:
            self->unk_0x180 = 60;
            break;
        case 8:
            self->mState = 3;
            self->mPos.z = 0.0f;
            break;
    }

    Vec3f_set(&self->unk_0x28C, 0.0f, 0.0f, 0.0f);
    Vec3f_set(&self->mVelocity, 0.0f, 0.0f, 0.0f);
    Rect2f_set(&self->unk_0x080, -7.0f, -4.0f, 7.0f, 4.0f);
    if (self->mKind == 5 || self->unk_0x274 != 0) {
        Rect2f_set(&self->unk_0x060, -7.0f, -23.0f, 7.0f, 7.0f);
    } else {
        Rect2f_set(&self->unk_0x060, -8.0f, -32.0f, 8.0f, 16.0f);
    }

    if (lbl_8053AAF8->unk_0x7F == 0) {
        fn_801F3668(self);
    } else if (self->unk_0x283 == 1 && lbl_8053AAF8->unk_0x7E == 0) {
        fn_801F3668(self);
    } else if (self->unk_0x285 == 1) {
        self->mPrevState = self->mState;
        self->mState = 1;
    }
}
