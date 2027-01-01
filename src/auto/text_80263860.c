// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* same object as in text_802632A8.c */
struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mId;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position of the held actor
    /* 0x0300 */ u8 unk_0x300[0x35C - 0x300];
    /* 0x035C */ Vec3f unk_0x35C;
    /* 0x0368 */ u8 unk_0x368[0x3B4 - 0x368];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3FC - 0x3E0];
    /* 0x03FC */ u8 unk_0x3FC; // animation timer
    /* 0x03FD */ u8 unk_0x3FD; // animation frame
    /* 0x03FE */ u8 unk_0x3FE[0x459 - 0x3FE];
    /* 0x0459 */ u8 unk_0x459;
    /* 0x045A */ u8 unk_0x45A[0xD68 - 0x45A];
    /* 0x0D68 */ s32 unk_0xD68; // actor id
    /* 0x0D6C */ u32 mActorName;
};

struct UnkActor {
    virtual void unk_0x08();
    virtual void unk_0x0C();
    virtual void unk_0x10();
    virtual void unk_0x14();
    virtual void unk_0x18();
    virtual void unk_0x1C();
    virtual void unk_0x20();
    virtual void unk_0x24();
    virtual void unk_0x28();
    virtual void unk_0x2C();
    virtual void unk_0x30();
    virtual void unk_0x34();
    virtual void unk_0x38();
    virtual void unk_0x3C();
    virtual void unk_0x40();
    virtual void unk_0x44();
    virtual void unk_0x48();
};

extern "C" {
extern f32 lbl_80539D44[];         // __float_epsilon
extern const Vec3f lbl_8046B310[]; // offsets of the held actor, 5 frames for each direction
extern void* lbl_8053AC98;
extern const f32 lbl_80540150; /* 0.0f */
extern const f32 lbl_80540178; /* 0.5f */
extern const f32 lbl_8054017C; /* 32.0f */
extern const f32 lbl_80540188; /* 1.0f */
extern const f32 lbl_805401B4; /* 3.0f */
extern const f32 lbl_805401E0; /* -1.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
void fn_80206168(UnkActor* actor);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025EB18(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
u8 fn_802A3164(void* self, const Vec3f* pos, s32 id, s32 layer);
void fn_80263860(UnkPlayer* self);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(const __vec2x32float__*)&other->x;
    self->z = other->z;
}

static inline void Vec3f_addTo(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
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

    if (x <= lbl_80540150) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_80540178 * guess * (lbl_805401B4 - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_8054017C * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}

/* moves the held actor to its place for the current animation frame */
static inline void UnkPlayer_updateHeldPos(UnkPlayer* self) {
    const Vec3f* offset = &lbl_8046B310[self->unk_0x3FD + self->mDirection * 5];

    Vec3f_set(&self->unk_0x2F4, offset->x, offset->y, offset->z);
    Vec3f_addTo(&self->unk_0x2F4, &self->mPos);
}

void fn_80263860(UnkPlayer* self) {
    self->unk_0x3FC++;
    if (self->unk_0x3FC < 8) {
        self->unk_0x3FD = 0;
    } else if (self->unk_0x3FC < 9) {
        self->unk_0x3FD = 1;
    } else if (self->unk_0x3FC < 10) {
        self->unk_0x459 = 1;
        self->unk_0x3FD = 2;
    } else if (self->unk_0x3FC < 18) {
        self->unk_0x3FD = 3;
        if (self->unk_0x3FC == 11 && self->mActorName == 'TZOK') {
            UnkActor* actor = fn_801F666C(fn_801F856C(), self->unk_0xD68);

            if (actor != 0) {
                fn_80206168(actor);
            }
        }
    } else if (self->unk_0x3FC < 22) {
        self->unk_0x3FD = 4;
    } else {
        self->unk_0x3FD = 2;
        fn_80251AEC(self, 0x12);
    }

    UnkPlayer_updateHeldPos(self);

    if (self->unk_0x3FD == 2) {
        Vec3f pos;

        Vec3f_copy(&pos, &self->unk_0x2F4);
        pos.z = lbl_80540150;
        if (fn_802A3164(lbl_8053AC98, &pos, self->mId, self->mLayer)) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), self->unk_0xD68);

            if (actor != 0) {
                actor->unk_0x48();
            }
        }
    }

    if (fn_8025EB18(self)) {
        self->unk_0x3FD = 1;
        self->unk_0x459 = 0;
        UnkPlayer_updateHeldPos(self);
        if (fn_80047090(&self->unk_0x35C) < lbl_80540188) {
            const Vec3f* direction = &lbl_8046B310[self->mDirection * 5 + 2];

            Vec3f_set(&self->unk_0x35C, direction->x, direction->y, direction->z);
            self->unk_0x35C.z = lbl_80540150;
            Vec3f_normalize(&self->unk_0x35C);
            Vec3f_scale(&self->unk_0x35C, lbl_805401E0);
        }
    }
    fn_80268B3C(self);
}
