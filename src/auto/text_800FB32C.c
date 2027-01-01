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

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

/* same class as in text_800F8210.c */
struct UnkClass_800F8210 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x0D */ u8 mType;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s16 unk_0x14;
    /* 0x16 */ u8 unk_0x16;
}; // size 0x18

/* same actor as in text_800FCF80.c */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xB0 - 0x48];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x238 - 0xB4];
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ u8 unk_0x23C[0x256 - 0x23C];
    /* 0x256 */ u8 mHitTimer;
    /* 0x257 */ u8 unk_0x257; /* bounces so far */
    /* 0x258 */ u8 unk_0x258[0x262 - 0x258];
    /* 0x262 */ u16 mAngle;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x278 - 0x26C];
    /* 0x278 */ u8 mAnimFrame;
    /* 0x279 */ u8 unk_0x279[0x290 - 0x279];
    /* 0x290 */ UnkClass_800F8210 unk_0x290;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern f32 lbl_80534C00[];     /* atan table */
extern const f32 lbl_8053BFAC; /* 0.0f */
extern const f32 lbl_8053BFC0; /* 0.3f */
extern const f32 lbl_8053BFC4;
extern const f32 lbl_8053BFC8;
extern const f32 lbl_8053BFCC; /* 1.0f */
extern const f32 lbl_8053BFF0; /* 2.0f */
extern const f32 lbl_8053BFF4; /* 5.0f */
extern const f32 lbl_8053C050; /* radians to s16 angle */
extern const f32 lbl_8053C080; /* gravity */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_800FA1A4(UnkActor* self);
void fn_800FB6E0(UnkActor* self, s32 arg1);
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_8013CC50(s32 layer, const Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);
void fn_800FB32C(UnkActor* self);
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053C050;
}

static inline f32 dotProduct(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    return x0 * x1 + y0 * y1 + z0 * z1;
}

/* fn_800F8210, inlined */
static inline void UnkClass_800F8210_start(UnkClass_800F8210* self, s32 layer, Vec3f pos, u8 type) {
    f32 strength;

    self->mPos.x = pos.x;
    self->mPos.y = pos.y;
    self->mPos.z = pos.z;
    self->unk_0x0C = 1;
    self->unk_0x10 = lbl_8053BFAC;
    self->unk_0x14 = 0;
    self->unk_0x16 = 0;
    self->mType = type;

    switch (self->mType) {
        case 0:
            strength = lbl_8053BFC0;
            break;
        case 1:
            strength = lbl_8053BFC4;
            break;
        case 2:
            strength = lbl_8053BFC8;
            break;
        default:
            strength = lbl_8053BFC0;
            break;
    }
    if (layer < 8) {
        fn_802F601C(lbl_8053AB10->unk_0x20, &self->mPos, 2, 0, strength, lbl_8053BFCC);
    }
}
#pragma cplusplus reset
