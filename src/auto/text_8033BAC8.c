// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    void zero();

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Box2f {
    void set(f32 left_, f32 top_, f32 right_, f32 bottom_) {
        left = left_;
        top = top_;
        right = right_;
        bottom = bottom_;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

/* 'FLYO' actor, same as in text_8033B9D8.c */
struct UnkActor_8033BAC8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Box2f unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Box2f unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x114 - 0x10C];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x230 - 0x118];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ s16 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244; /* order */
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C; /* kind of object */
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258;
    /* 0x25A */ s16 unk_0x25A;
    /* 0x25C */ s16 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C; /* lowest order among the 'FLYO' actors */
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274; /* difference to the next lower order */
    /* 0x278 */ u8 unk_0x278;  /* this actor has the lowest order */
    /* 0x27C */ Vec3f unk_0x27C;
    /* 0x288 */ const char* mSceneName;
};

extern "C" {
extern const f32 lbl_805420E8; /* 0.0f */
extern const f32 lbl_80542114; /* 16.0f */
extern const f32 lbl_8054211C; /* 8.0f */
extern const f32 lbl_80542138; /* -3.5f */
extern const f32 lbl_8054213C; /* 3.5f */
extern const f32 lbl_80542140; /* -7.0f */
extern const f32 lbl_80542144; /* 7.0f */
extern const f32 lbl_80542148; /* -30.0f */
extern const f32 lbl_8054214C; /* 30.0f */
extern const f32 lbl_80542150; /* -40.0f */
extern const f32 lbl_80542154; /* 40.0f */
extern const f32 lbl_80542158; /* -14.0f */
extern const f32 lbl_8054215C; /* 14.0f */

void* fn_802D6A9C(void);
const char* fn_802D9C4C(void* scene); /* the scene's name */
void fn_8033BAC8(UnkActor_8033BAC8* self);
}

inline void Vec3f::zero() {
    x = y = z = lbl_805420E8;
}
#pragma cplusplus reset
