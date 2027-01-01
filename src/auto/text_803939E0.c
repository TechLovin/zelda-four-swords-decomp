// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkActor_803939E0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mTimer;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mPlayer;
} UnkActor_803939E0;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_805431A8; // 0.2f
extern const f32 lbl_805431AC; // -3.0f
extern const f32 lbl_805431B0; // 1.0f
extern const f32 lbl_805431C4; // 32.0f

u8 fn_80230188(s32 player);
s32 fn_8023BC38(s32 index);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_80393514(UnkActor_803939E0* self);

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

void fn_803939E0(UnkActor_803939E0* self) {
    if (self->mType == 0 || self->mType == 4) {
        fn_80393514(self);
    } else if (self->mType == 1) {
        if (self->mTimer >= 80) {
            s32 time = 90 - self->mTimer;

            self->mVelocity.y = lbl_805431AC * (lbl_805431B0 - (f32)(time * time / 100));
            Vec3f_add(&self->mPos, &self->mVelocity);
        }
        if (self->mTimer-- == 0) {
            self->unk_0x11C = 0;
        }
    } else if (self->mType == 2) {
        self->mVelocity.x = lbl_805431A8 * sinShort(self->mTimer % 60 * 0x400);
        Vec3f_add(&self->mPos, &self->mVelocity);
        if (self->mTimer-- == 0) {
            self->unk_0x11C = 0;
        }
    } else if (self->mType == 3 || self->mType == 5 || self->mType == 6 || self->mType == 7) {
        Vec3f_set(&self->mPos, fn_8023E724(self->mPlayer)->x, fn_8023E724(self->mPlayer)->y - lbl_805431C4,
                  fn_8023E724(self->mPlayer)->z);
        if (!fn_80230188(self->mPlayer) && fn_8023BC38(self->mPlayer) <= 0) {
            self->unk_0x11C = 0;
        }
    }
}
