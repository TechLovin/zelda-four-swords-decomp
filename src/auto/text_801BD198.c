// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

typedef struct UnkActor_801BD198 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x290];
    /* 0x2A8 */ s32 mPartCount;
    /* 0x2AC */ s32 mPartIds[17]; /* actor ids, real length unknown */
    /* 0x2F0 */ s32 mSwitch;      /* reverses the rotation while set */
    /* 0x2F4 */ s32 mFirstPart;   /* distance of the first part, in tiles */
    /* 0x2F8 */ s16 mAngleSpeed;
    /* 0x2FA */ s16 mAngle;
    /* 0x2FC */ s16 mPartAngle;
} UnkActor_801BD198;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_801BD8C0(void* self, const Vec3f* pos, s16 angle);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline BOOL isSwitchOn(s32 bit) {
    return bit != 0 && fn_802D800C(fn_802D6A9C(), bit);
}

static inline s16 getAngleSpeed(UnkActor_801BD198* self) {
    s16 speed = self->mAngleSpeed;

    if (isSwitchOn(self->mSwitch)) {
        speed = -speed;
    }
    return speed;
}

/* speed, reversed while the switch is on */
static inline s16 applySwitch(s16 speed, s32 bit) {
    if (bit != 0 && fn_802D800C(fn_802D6A9C(), bit)) {
        speed = -speed;
    }
    return speed;
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void Vec3f_addXY(Vec3f* self, f32 x, f32 y) {
    self->x += x;
    self->y += y;
}

void fn_801BD198(UnkActor_801BD198* self) {
    Vec3f pos;
    f32 stepX;
    f32 stepY;
    s32 i;

    self->mAngle += getAngleSpeed(self);
    if (getAngleSpeed(self) < 0) {
        self->mPartAngle = self->mAngle - 0x4000;
    } else {
        self->mPartAngle = self->mAngle + 0x4000;
    }

    Vec3f_copy(&pos, &self->mPos);
    stepX = getSin(self->mAngle) * 16.0f;
    stepY = getCos(self->mAngle) * 16.0f;
    pos.x += self->mFirstPart * stepX;
    pos.y += self->mFirstPart * stepY;

    for (i = 0; i < self->mPartCount; i++) {
        fn_801BD8C0(fn_801F666C(fn_801F856C(), self->mPartIds[i]), &pos, self->mPartAngle);
        pos.x += stepX;
        pos.y += stepY;
    }
}
