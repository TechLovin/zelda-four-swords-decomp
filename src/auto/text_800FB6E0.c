// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator-=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

/* same actor as in text_800FCF80.c */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ u8 unk_0x23C[0x257 - 0x23C];
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ u8 unk_0x258[0x262 - 0x258];
    /* 0x262 */ u16 mAngle;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ f32 mScale;
    /* 0x270 */ u8 unk_0x270[0x288 - 0x270];
    /* 0x288 */ s32 unk_0x288[2]; /* ids of the second group of 'WRTC' actors */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053BFA8;     /* 8.0f */
extern const f32 lbl_8053BFAC;     /* 0.0f */
extern const f32 lbl_8053BFCC;     /* 1.0f */
extern const f32 lbl_8053BFD4;     /* 10000.0f */
extern const f32 lbl_8053BFE8;     /* 1.5f */
extern const f32 lbl_8053BFF4;     /* 5.0f */
extern const f32 lbl_8053C048;     /* 50.0f */
extern const f32 lbl_8053C050;     /* radians to s16 angle */
extern const f32 lbl_8053C054;     /* -26.0f */
extern const f32 lbl_8053C058;     /* -50.0f */
extern const f32 lbl_8053C05C;     /* 26.0f */
extern const f32 lbl_8053C084;     /* 70.0f */
extern const f32 lbl_8053C088;     /* 8192.0f */
extern const f32 lbl_8053C08C;     /* 1.4f */

f32 fn_80047090(const Vec3f& vec);               /* PSVECMag */
f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_800FB6E0(UnkActor* self, s32 arg1);
}

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053C050;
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BFCC;
}

static inline void UnkRect_setScaled(UnkRect* self, f32 scale) {
    self->left = lbl_8053C054 * scale;
    self->top = lbl_8053C058 * scale;
    self->right = lbl_8053C05C * scale;
    self->bottom = lbl_8053BFAC;
}

void fn_800FB6E0(UnkActor* self, s32 arg1) {
    f32 distance;
    s32 direction;
    s32 player;
    u16 angle;

    angle = 0;
    distance = lbl_8053BFAC;
    direction = 0;
    player = 0;
    fn_801EEC98(self, self->mId, &angle, &direction, &distance, &player, 0, 0);
    if (player != -1 && distance < lbl_8053C048) {
        self->mAngle = angle;
    } else {
        if (!(self->mFlags & 8)) {
            distance = lbl_8053BFD4;
        } else {
            UnkActor* child0 = (UnkActor*)fn_801F666C(fn_801F856C(), self->unk_0x288[0]);
            UnkActor* child1 = (UnkActor*)fn_801F666C(fn_801F856C(), self->unk_0x288[1]);
            Vec3f diff1(self->mPos);
            Vec3f diff0(self->mPos);

            diff0 -= child0->mPos;
            diff1 -= child1->mPos;
            if (fn_80047090(diff0) < fn_80047090(diff1)) {
                angle = atan2Angle(-diff0.x, -diff0.y);
            } else {
                angle = atan2Angle(-diff1.x, -diff1.y);
            }
        }
        if (distance < lbl_8053C084) {
            self->mAngle = angle;
        } else {
            self->mAngle += (s16)(0x2000 - (s32)(lbl_8053C088 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)));
        }
    }

    self->mVelocity.x = lbl_8053BFE8 * JMASSin(self->mAngle);
    self->mVelocity.y = lbl_8053BFE8 * JMASCos(self->mAngle);
    if (arg1 == 1) {
        self->mVelocity.z = lbl_8053BFA8;
        self->unk_0x257 = 0;
        fn_801F0E34(self, 0x4002B, 0);
    } else {
        self->mVelocity.z = lbl_8053BFF4;
        self->unk_0x257++;
        fn_801F0E34(self, 0x400CA, 0);
    }
    self->mFlags |= 4;
    self->mFlags &= ~0x10;
    UnkRect_setScaled(&self->mRect, lbl_8053C08C * self->mScale);
    self->mState = 7;
    self->unk_0x268 = 1;
    self->unk_0x264 = 0;
}
