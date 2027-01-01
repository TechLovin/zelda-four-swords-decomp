// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    Vec3f() {}
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkRect {
    f32 getWidth() const { return right - left; }
    f32 getHeight() const { return bottom - top; }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    const UnkRect& getLayerBox(s32 layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }

    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect unk_0xDC; // layers 8 and up
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x194 - 0x9C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x23C - 0x195];
    /* 0x23C */ s32 unk_0x23C; // 'OKTM': frames until it has crossed the layer box
};

struct UnkStruct_8053AAF8 {
    u32 getRandom() {
        mRandomSeed = mRandomSeed * 0x19660D + 0x3C6EF35F;
        return mRandomSeed;
    }

    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const f32 lbl_8053FEC0; // 0.0f
extern const f32 lbl_8053FEC4; // 0.5f
extern const f32 lbl_8053FEC8; // 64.0f
extern const f32 lbl_8053FECC; // 32.0f
extern const f32 lbl_8053FED0; // 1.0f / 16.0f
extern const f32 lbl_8053FED4; // 15.0f
extern const f32 lbl_8053FED8; // 2.0f
extern const f32 lbl_8053FEDC; // 1.0f
extern const f32 lbl_8053FEE0; // 7.0f
extern const f32 lbl_8053FEE4; // 3.2f
extern const f32 lbl_8053FEE8; // 0.6f
extern const f32 lbl_8053FEEC; // 16.0f

void* fn_801F856C(void); /* actor manager */
UnkActor* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkScene* fn_802D6A9C(void);
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 getRandomF() {
    return bitsToFloat((lbl_8053AAF8->getRandom() >> 9) | 0x3F800000) - lbl_8053FEDC;
}

/* random number in [-1, 1) */
static inline f32 getRandomSignedF() {
    return lbl_8053FED8 * getRandomF() - lbl_8053FEDC;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80222730(UnkActor* self) {
    s32 layer = self->mLayer;
    const UnkRect& box = fn_802D6A9C()->getLayerBox(layer);
    f32 width = 0.5f * box.getWidth();
    f32 distance = 64.0f + (32.0f + box.getHeight());
    s32 count = (s32)(0.0625f * width) + 1;
    f32 x = self->mPos.x - 0.5f * width;
    f32 y = box.top - 32.0f;
    s32 i;

    for (i = 0; i < count; i++) {
        f32 offsetY = 15.0f * getRandomSignedF();
        f32 offsetX = 7.0f * getRandomSignedF();
        Vec3f pos(x + offsetX, y + offsetY, 0.0f);
        s32 id = fn_801F9484(fn_801F856C(), 'OKTM', self->mLayer, &pos, 5, -1, -1);

        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != 0) {
                actor->mDirection = 2;
                Vec3f velocity(lbl_8053FEC0, lbl_8053FEE8 * getRandomSignedF() + lbl_8053FEE4, lbl_8053FEC0);
                Vec3f_copy(&actor->mVelocity, &velocity);
                actor->unk_0x194 = 1;
                actor->unk_0x23C = distance * (lbl_8053FEDC / actor->mVelocity.y);
            }
        }
        x += lbl_8053FEEC;
    }
}
#pragma cplusplus reset
