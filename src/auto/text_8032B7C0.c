// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

/* same actor as in text_8032B3F8.c */
struct UnkActor_8032B0A4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x94 - 0x48];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x260 - 0x234];
    /* 0x260 */ s32 mBounceCount;
    /* 0x264 */ u8 unk_0x264[0x27E - 0x264];
    /* 0x27E */ u8 unk_0x27E; /* touches a wall */
    /* 0x27F */ u8 unk_0x27F[0x283 - 0x27F];
    /* 0x283 */ u8 unk_0x283;
    /* 0x284 */ Vec3f unk_0x284; /* normal of the wall */
    /* 0x290 */ u8 unk_0x290[0x29C - 0x290];
    /* 0x29C */ Vec3f unk_0x29C;
};

extern "C" {
extern const f32 lbl_80541D88; /* 0.0f */
extern const f32 lbl_80541D98;
extern const f32 lbl_80541DA0; /* 2.0f */
extern const f32 lbl_80541DB0; /* -2.0f */
extern const f32 lbl_80541DB8;
extern const f32 lbl_80541DBC;
extern const f32 lbl_80541DC0;

u8 fn_801F2618(UnkActor_8032B0A4* actor, Vec3f* normal, s32 arg2);
s32 fn_8023A240(void);
Vec3f* fn_8023A478(s32 player);
u8 fn_8023A51C(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
UnkScene* fn_802D6A9C(void);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline f32 squaredDistanceXY(const Vec3f* a, const Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return dx * dx + dy * dy;
}
#pragma cplusplus reset
