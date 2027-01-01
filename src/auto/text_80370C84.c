// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on
struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
};

struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) { copy(other); }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    void zero();

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum.add(b);
    return sum;
}

/* same actor as in text_8036FDAC.c */
struct UnkActor_80370C84 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x198 - 0x48];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x240 - 0x23C];
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ u8 unk_0x244[0x294 - 0x244];
    /* 0x294 */ Vec3f mPartPos[4];
    /* 0x2C4 */ Vec3f mPartHome[4];
    /* 0x2F4 */ Vec3f mPartVelocity[4];
    /* 0x324 */ u8 unk_0x324[0x330 - 0x324];
    /* 0x330 */ s32 unk_0x330[4];
    /* 0x340 */ s32 unk_0x340[4];
    /* 0x350 */ s32 unk_0x350[4];
    /* 0x360 */ u8 unk_0x360[0x398 - 0x360];
    /* 0x398 */ u8 unk_0x398;
};

extern "C" {
extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern void* lbl_8053AD70;
extern const f32 lbl_80542DC4; /* 0.0f */
extern const f32 lbl_80542DC8; /* 16.0f */
extern const f32 lbl_80542DE8; /* 2232.0f */
extern const f32 lbl_80542DEC; /* 1624.0f */

void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
s32 fn_80230498(s32 player, const Vec3f& pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80230AD4(s32 player);
u8 fn_8023EFEC(s32 player);
void fn_803703C8(UnkActor_80370C84* self);
void fn_8037AE30(void* self);
u8 fn_8038BD08(s32 player, s32 message, s32 layer, Vec3f pos, s32 arg4);
}

inline void Vec3f::zero() {
    x = y = z = lbl_80542DC4;
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}
#pragma cplusplus reset
