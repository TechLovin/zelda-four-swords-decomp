// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 z_ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = z_;
    }
    void add(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// same object as in text_803721F4.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234; // 0..3
    /* 0x238 */ s32 unk_0x238; // counter
    /* 0x23C */ u8 unk_0x23C[0x264 - 0x23C];
    /* 0x264 */ Vec3f mPlayerPos[4];
    /* 0x294 */ Vec3f unk_0x294[4]; // positions
    /* 0x2C4 */ Vec3f unk_0x2C4[4]; // target positions
    /* 0x2F4 */ Vec3f unk_0x2F4[4]; // velocities
    /* 0x324 */ u8 unk_0x324[0x340 - 0x324];
    /* 0x340 */ s32 unk_0x340[4];
    /* 0x350 */ u8 unk_0x350[0x398 - 0x350];
    /* 0x398 */ u8 unk_0x398;
    /* 0x399 */ u8 unk_0x399[0x3B0 - 0x399];
    /* 0x3B0 */ void* unk_0x3B0[4]; // objects placed at the positions
};

extern "C" {
extern void* lbl_8053AF80;
extern const f32 lbl_80542DC0; // 48.0f
extern const f32 lbl_80542DC4; // 0.0f

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
void fn_80371D50(UnkActor* self, s32 arg1);
void fn_8037B374(void* self, const Vec3f* pos, s32 time);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

#pragma use_lmw_stmw on
