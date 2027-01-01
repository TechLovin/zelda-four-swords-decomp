// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x344 */ Vec3f mVelocity;
    /* 0x350 */ u8 unk_0x350[0x3FA - 0x350];
    /* 0x3FA */ u8 unk_0x3FA; /* number of bounces */
    /* 0x3FB */ u8 unk_0x3FB;
    /* 0x3FC */ u8 unk_0x3FC; /* wait timer */
    /* 0x3FD */ u8 unk_0x3FD;
    /* 0x3FE */ u8 unk_0x3FE[0xC84 - 0x3FE];
    /* 0xC84 */ f32 unk_0xC84;
    /* 0xC88 */ f32 unk_0xC88;
    /* 0xC8C */ f32 unk_0xC8C;
} UnkPlayer;

u8 fn_802517F8(UnkPlayer* self, u8 arg1);
u8 fn_802518AC(UnkPlayer* self, u8 arg1);
u8 fn_80251AEC(UnkPlayer* self, s32 state); /* requests a state change */
void fn_802685D4(UnkPlayer* self);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_80281E98(UnkPlayer* self) {
    if (self->unk_0x3FC != 0) {
        self->unk_0x3FC--;
    } else {
        self->mVelocity.y -= 0.1f;
        if (self->mVelocity.y <= -1.0f) {
            self->mVelocity.y = -1.0f;
        }
        if (self->mVelocity.x > 0.0f) {
            self->mVelocity.x += 0.1f;
            if (self->mVelocity.x > 5.0f || fn_802517F8(self, 0)) {
                Vec3f_set(&self->mVelocity, -1.0f, 3.0f, 0.0f);
                self->unk_0x3FC = 10;
                self->unk_0x3FA++;
            }
        } else {
            self->mVelocity.x -= 0.1f;
            if (self->mVelocity.x < -5.0f || fn_802517F8(self, 0)) {
                Vec3f_set(&self->mVelocity, 1.0f, 3.0f, 0.0f);
                self->unk_0x3FC = 10;
                self->unk_0x3FA++;
            }
        }
    }
    if (self->unk_0x3FC == 0) {
        Vec3f_add(&self->mPos, &self->mVelocity);
    }
    if ((self->unk_0x3FA >= 2 && self->mVelocity.y <= 0.0f) || self->unk_0x3FD == 1 || fn_802518AC(self, 0)) {
        self->unk_0x3FD = 1;
        self->mVelocity.x = 0.0f;
        self->mVelocity.y = 0.0f;
        self->mVelocity.z = 0.0f;
        self->mPos.z = 0.0f;
        if (self->unk_0xC8C >= 1.0f) {
            fn_80251AEC(self, 0);
        }
    } else {
        self->unk_0xC84 = 1.0f;
        self->unk_0xC88 = 1.0f;
        self->unk_0xC8C = 0.5f;
    }
    fn_802685D4(self);
}
