// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
extern "C" {
extern f32 lbl_80539D44[]; /* __float_epsilon */
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    return 0.5f * guess * (3.0f - x * (guess * guess));
}

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) { copy(other); }

    void copy(const Vec3f& other) {
        __vec2x32float__ otherXY = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = otherXY;
        z = otherZ;
    }
    void sub(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x - *(const __vec2x32float__*)&other.x;
        z -= other.z;
    }
    void scale(f32 factor) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x * factor;
        z *= factor;
    }
    f32 squared() const { return x * x + y * y + z * z; }
    void normalize() {
        f32 lengthSq = squared();

        if (!(lengthSq <= 32.0f * lbl_80539D44[0])) {
            scale(invSqrt(lengthSq));
        }
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator-(const Vec3f& a, const Vec3f& b) {
    Vec3f result(a);

    result.sub(b);
    return result;
}

struct Rect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
};

struct JPABaseEmitter;
class UnkActor;

extern "C" {
extern void* lbl_8053AC98;

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
void fn_801F0E34(UnkActor* self, u32 soundId, s32 arg2);
s32 fn_801F2718(UnkActor* self, u32 type); /* id of a touching actor of that type */
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_802A381C(void* self, const Vec3f* pos, s32 layer, s32 tile);
void* fn_802D6A9C(void); /* scene */
void fn_802D79E8(void* scene, s32 layer, s32 arg2, f32 arg3, f32 arg4);
}

// same actor as in text_80295C40.c, text_80295EE8.c and text_8029B2EC.c
class UnkActor {
public:
    s32 getParamsLayer() const {
        s32 layer = (mParams >> 7) & 0x1F;

        return layer == 0 ? 0 : layer + 7;
    }

    // puts the actor's tiles into the layer's map
    void setTiles() {
        if (!mHasTiles) {
            mHasTiles = TRUE;

            Vec3f pos(mPos);
            pos.x += unk_0x060.x1;
            pos.y += unk_0x060.y1;
            pos.x += 8.0f;
            pos.y += 8.0f;
            pos.z = 0.0f;

            Vec3f tilePos(pos);
            for (s32 i = 0; i < 6; i++) {
                tilePos.y = pos.y;
                for (s32 j = 0; j < 6; j++) {
                    fn_802A381C(lbl_8053AC98, &tilePos, 0, mTiles[i][j]);
                    fn_802A381C(lbl_8053AC98, &tilePos, 1, 0);
                    tilePos.y += 16.0f;
                }
                tilePos.x += 16.0f;
            }
        }
    }

    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u16 unk_0x094; // state
    /* 0x096 */ u8 unk_0x096[0x11C - 0x96];
    /* 0x11C */ u8 unk_0x11C; // cleared when the actor isn't needed
    /* 0x11D */ u8 unk_0x11D[0x24C - 0x11D];
    /* 0x24C */ u8 mHasTiles;
    /* 0x24D */ u8 unk_0x24D[0x25C - 0x24D];
    /* 0x25C */ s32 unk_0x25C[4]; // actor ids
    /* 0x26C */ s32 unk_0x26C[4]; // actor ids
    /* 0x27C */ s32 unk_0x27C[8]; // actor ids
    /* 0x29C */ s32 unk_0x29C;    // used entries of unk_0x25C
    /* 0x2A0 */ s32 unk_0x2A0;    // used entries of unk_0x26C
    /* 0x2A4 */ s32 unk_0x2A4;    // used entries of unk_0x27C
    /* 0x2A8 */ u8 unk_0x2A8[0x2BA - 0x2A8];
    /* 0x2BA */ u8 unk_0x2BA;
    /* 0x2BB */ u8 unk_0x2BB[0x2C4 - 0x2BB];
    /* 0x2C4 */ s32 mMoveTimer;    // frames left, counts down
    /* 0x2C8 */ s32 mMoveDuration; // start value of mMoveTimer
    /* 0x2CC */ s32 unk_0x2CC;
    /* 0x2D0 */ Vec3f mMoveVelocity;
    /* 0x2DC */ u8 unk_0x2DC[0x2FC - 0x2DC];
    /* 0x2FC */ JPABaseEmitter* mEmitters[2][2];
    /* 0x30C */ u8 unk_0x30C[0x3B0 - 0x30C];
    /* 0x3B0 */ u16 mTiles[6][6];
};
#pragma cplusplus reset
