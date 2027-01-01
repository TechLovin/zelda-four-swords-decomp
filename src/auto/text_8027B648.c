// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x30C - 0x14];
    /* 0x030C */ Vec3f unk_0x030C;
    /* 0x0318 */ u8 unk_0x0318[0x3B4 - 0x318];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x03E0[0x3FA - 0x3E0];
    /* 0x03FA */ u8 unk_0x03FA; /* animation frame */
    /* 0x03FB */ u8 unk_0x03FB[0xB38 - 0x3FB];
    /* 0x0B38 */ s32 unk_0x0B38; /* id of the 'SWBM' actor, < 0: none */
    /* 0x0B3C */ u8 unk_0x0B3C[0xB6C - 0xB3C];
    /* 0x0B6C */ s32 unk_0x0B6C; /* layer of the 'SWBM' actor */
    /* 0x0B70 */ u8 unk_0x0B70[0x11AC - 0xB70];
    /* 0x11AC */ s32 unk_0x11AC;
    /* 0x11B0 */ u8 unk_0x11B0[0x11C0 - 0x11B0];
    /* 0x11C0 */ s16 unk_0x11C0; /* angle */
    /* 0x11C2 */ u8 unk_0x11C2[0x12BC - 0x11C2];
    /* 0x12BC */ JPABaseEmitter* unk_0x12BC;
} UnkPlayer;

extern "C" {
extern const Vec2f lbl_8046BD88[4]; /* offset of the 'SWBM' actor per direction */
extern SinCosEntry lbl_8052EBC0[];  /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];          /* __float_epsilon */
extern void* lbl_8053AC98;
extern const f32 lbl_8054028C; /* 0.0f */
extern const f32 lbl_80540290; /* 6.0f */
extern const f32 lbl_80540298; /* 32.0f */
extern const f32 lbl_8054029C; /* 0.5f */
extern const f32 lbl_805402A0; /* 3.0f */
extern const f32 lbl_805402CC; /* 20.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_8023434C(s32 index);
s32 fn_80237774(s32 index);         /* health */
s32 fn_80237810(s32 index);
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80240808(UnkPlayer* player);  /* has a leader */
u8 fn_80241284(UnkPlayer* player);
s32 fn_80241544(UnkPlayer* player);
s32 fn_802417CC(UnkPlayer* player);
s32 fn_8024189C(UnkPlayer* player); /* health */
s32 fn_802486A0(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
void fn_80274988(UnkPlayer* player);
void fn_8027FA08(UnkPlayer* player, Vec3f* pos); /* where the player should go */
void fn_802A20F0(void* self, Vec3f* pos, s32 player, s32 layer, s32 arg4, s32 arg5);
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&other->x;
    f32 z = other->z;

    *(__vec2x32float__*)&self->x = xy;
    self->z = z;
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f temp;

    Vec3f_copy(&temp, a);
    Vec3f_subFrom(&temp, b);
    Vec3f_copy(dst, &temp);
}

static inline void Vec3f_setDifference(Vec3f* self, const Vec3f* a, const Vec3f* b) {
    Vec3f difference;

    Vec3f_sub(&difference, a, b);
    Vec3f_copy(self, &difference);
}

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8054028C) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8054029C * guess * (lbl_805402A0 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_80540298 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void spawnSwordBeam(UnkPlayer* self, s32 direction) {
    if (self->unk_0x0B38 < 0 &&
        ((fn_80241284(self) && self->unk_0x11AC == 1 && fn_80241544(self) >= 2) ||
         (fn_80240808(self) ? fn_80237774(fn_80240644(self)) >= fn_80237810(fn_80240644(self))
                            : fn_8024189C(self) >= fn_802417CC(self)))) {
        Vec3f pos;

        pos.x = self->mPos.x;
        pos.y = self->mPos.y;
        pos.z = self->mPos.z;
        pos.x += lbl_8046BD88[direction].x;
        pos.y += lbl_8046BD88[direction].y;
        if (fn_80241284(self) && self->unk_0x11AC == 1) {
            s32 index = self->mIndex;

            self->unk_0x0B38 = fn_801F9484(fn_801F856C(), 'SWBM', self->mLayer, &pos,
                                           (index & 3) | ((direction & 3) << 4) | 0x100, -1, index);
        } else {
            s32 index = self->mIndex;

            self->unk_0x0B38 = fn_801F9484(fn_801F856C(), 'SWBM', self->mLayer, &pos,
                                           (index & 3) | ((direction & 3) << 4), -1, index);
        }
        if (self->unk_0x0B38 >= 0) {
            self->unk_0x0B6C = self->mLayer;
        }
    }
}

extern "C" void fn_8027B648(UnkPlayer* self) {
    fn_80274988(self);
    if (fn_802486A0(self) == 3 && !fn_8023434C(self->mIndex) && self->unk_0x03FA >= 11 && self->unk_0x03FA < 35) {
        Vec3f offset;
        Vec3f step;
        Vec3f target;

        fn_8027FA08(self, &target);
        Vec3f_sub(&offset, &target, &self->mPos);
        Vec3f_copy(&step, &offset);
        step.z = lbl_8054028C;
        if (fn_80047090(&step) >= lbl_80540290) {
            Vec3f_normalize(&step);
            Vec3f_scale(&step, lbl_80540290);
            Vec3f_addTo(&self->mPos, &step);
        } else {
            self->mPos.x = target.x;
            self->mPos.y = target.y;
            self->mPos.z = target.z;
        }
    }

    fn_802A20F0(lbl_8053AC98, &self->unk_0x030C, self->mIndex, self->mLayer, 0, 1);
    fn_80268B3C(self);

    if (self->unk_0x03FA == 10) {
        s32 direction = self->mDirection;

        if (self->unk_0x0B38 < 0 &&
            ((fn_80241284(self) && self->unk_0x11AC == 1 && fn_80241544(self) >= 2) ||
             (fn_80240808(self) ? fn_80237774(fn_80240644(self)) >= fn_80237810(fn_80240644(self))
                                : fn_8024189C(self) >= fn_802417CC(self)))) {
            Vec3f pos;

            pos.x = self->mPos.x;
            pos.y = self->mPos.y;
            pos.z = self->mPos.z;
            pos.x += lbl_8046BD88[direction].x;
            pos.y += lbl_8046BD88[direction].y;
            if (fn_80241284(self) && self->unk_0x11AC == 1) {
                s32 index = self->mIndex;

                self->unk_0x0B38 = fn_801F9484(fn_801F856C(), 'SWBM', self->mLayer, &pos,
                                               (index & 3) | ((direction & 3) << 4) | 0x100, -1, index);
            } else {
                s32 index = self->mIndex;

                self->unk_0x0B38 = fn_801F9484(fn_801F856C(), 'SWBM', self->mLayer, &pos,
                                               (index & 3) | ((direction & 3) << 4), -1, index);
            }
            if (self->unk_0x0B38 >= 0) {
                self->unk_0x0B6C = self->mLayer;
            }
        }
    }

    if (self->unk_0x12BC != NULL) {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.x += lbl_805402CC * JMASCos(self->unk_0x11C0);
        pos.y += lbl_805402CC * JMASSin(self->unk_0x11C0);
        fn_8013CB44(self->unk_0x12BC, &pos, 0, 1, 1);
    }
}
