// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0x48];
    /* 0x48 */ u8 unk_0x48[8]; // buttons
    /* 0x50 */ u8 unk_0x50[0xB4 - 0x50];
    /* 0xB4 */ u8 unk_0xB4;
} UnkBF0;

typedef struct UnkActor {
    /* 0x0 */ void* vtable;
    /* 0x4 */ s32 mLayer;
    /* 0x8 */ u8 unk_0x8[0xC - 0x8];
    /* 0xC */ Vec3f mPos;
} UnkActor;

typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mId;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction
    /* 0x03EC */ u8 unk_0x3EC[0x3FC - 0x3EC];
    /* 0x03FC */ u8 unk_0x3FC; // animation timer
    /* 0x03FD */ u8 unk_0x3FD[0xAFC - 0x3FD];
    /* 0x0AFC */ u8 unk_0xAFC;
    /* 0x0AFD */ u8 unk_0xAFD[0xBF0 - 0xAFD];
    /* 0x0BF0 */ UnkBF0* unk_0xBF0;
    /* 0x0BF4 */ u8 unk_0xBF4[0x11F8 - 0xBF4];
    /* 0x11F8 */ s32 unk_0x11F8; // id of the actor the player is pulled to
    /* 0x11FC */ u8 unk_0x11FC[0x124D - 0x11FC];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_805400C0; /* 0.5f */
extern const f32 lbl_805400C4; /* 0.0f */
extern const f32 lbl_805400D8; /* 32.0f */
extern const f32 lbl_805400FC; /* 3.0f */
extern const f32 lbl_80540114; /* 6.0f */

void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_80268B3C(UnkPlayer* player);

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

static inline void Vec3f_scale(Vec3f* self, f32 scale) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x * scale;
    self->z *= scale;
}

static inline f32 Vec3f_squared(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* self) {
    return Vec3f_squared(self) <= lbl_805400D8 * lbl_80539D44[0];
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805400C4) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_805400C0 * guess * (lbl_805400FC - x * (guess * guess));
}

static inline void Vec3f_normalize(Vec3f* self) {
    f32 squared = Vec3f_squared(self);

    if (!(squared <= lbl_805400D8 * lbl_80539D44[0])) {
        Vec3f_scale(self, invSqrt(squared));
    }
}

/* same as fn_8025197C */
static inline u8 UnkPlayer_isButtonPressed(UnkPlayer* self, u8 arg1) {
    UnkBF0* temp = self->unk_0xBF0;
    int i;

    for (i = 0; i < 8; i++) {
        if (arg1 == 0 && i >= 4) {
            return FALSE;
        }
        if (temp->unk_0xB4 == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (temp->unk_0x48[i] == 1) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline void UnkPlayer_setDirection(UnkPlayer* self, s32 direction) {
    self->mDirection = direction;
    self->unk_0x3E8 = direction;
}

void fn_8025AED0(UnkPlayer* self) {
    s32 frame;

    self->unk_0x3FC++;
    frame = (self->unk_0x3FC >> 1) & 3;
    if (frame == 0) {
        UnkPlayer_setDirection(self, 0);
    } else if (frame == 1) {
        UnkPlayer_setDirection(self, 2);
    } else if (frame == 2) {
        UnkPlayer_setDirection(self, 1);
    } else {
        UnkPlayer_setDirection(self, 3);
    }
    fn_80268B3C(self);

    if (self->unk_0xAFC != 1 && !UnkPlayer_isButtonPressed(self, 1)) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), self->unk_0x11F8);

        if (actor != NULL && actor->mLayer == self->mLayer) {
            Vec3f step;
            Vec3f offset;

            Vec3f_sub(&offset, &actor->mPos, &self->mPos);
            Vec3f_copy(&step, &offset);
            step.z = lbl_805400C4;
            Vec3f_normalize(&step);
            if (!Vec3f_isZero(&step)) {
                Vec3f_scale(&step, lbl_80540114);
                Vec3f_addTo(&self->mPos, &step);
            }
            self->mPos.z = lbl_805400C4;
            return;
        }
    }
    self->unk_0x124D = 0;
    fn_80251AEC(self, 0);
}
