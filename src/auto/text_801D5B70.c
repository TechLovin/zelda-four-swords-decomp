// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x108 - 0x18];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x24C - 0x10C];
    /* 0x24C */ s32 unk_0x24C; /* frames spent in the state (inferred) */
    /* 0x250 */ s32 unk_0x250; /* length of the state (inferred) */
    /* 0x254 */ u8 unk_0x254[0x5C4 - 0x254];
    /* 0x5C4 */ Vec2f unk_0x5C4; /* position to move to */
    /* 0x5CC */ u8 unk_0x5CC[0x5D0 - 0x5CC];
    /* 0x5D0 */ u8 unk_0x5D0;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern f32 lbl_80539D44[];       // __float_epsilon
extern const f32 lbl_8053F0C8;   /* 0.0f */
extern const f32 lbl_8053F0D0;   /* 32.0f */
extern const f32 lbl_8053F0D8;   /* 1.0f */
extern const f32 lbl_8053F0F8;   /* 0.5f */
extern const f32 lbl_8053F0FC;   /* 3.0f */
extern const f32 lbl_8053F120;   /* 0.6f */
extern const f32 lbl_8053F124;
extern const f32 lbl_8053F128;

u8 fn_801CD2F8(s32 layer);
s32 fn_801D05F8(UnkActor* actor, Vec3f* pos, f32 range); /* player in range, -1 if none */
void fn_801D5D84(UnkActor* self, s32 state);             /* changes the state */
Vec3f* fn_8023E724(s32 player);                          /* the player's position */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F0D8;
}

static inline void Vec2f_set(Vec2f* v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053F0C8) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053F0F8 * guess * (lbl_8053F0FC - x * (guess * guess));
    return x;
}

/* Finds a player in range and the position to reach in that player's direction */
static inline u8 getPosTowardsPlayer(UnkActor* self, Vec2f* out) {
    u8 found = FALSE;
    s32 player = fn_801D05F8(self, &self->mPos, lbl_8053F124);

    if (player >= 0) {
        Vec3f* playerPos = fn_8023E724(player);
        f32 playerX = playerPos->x;
        f32 playerY = playerPos->y;

        found = TRUE;
        if (out != NULL) {
            Vec2f direction;
            f32 lengthSq;

            Vec2f_set(&direction, playerX - self->mPos.x, playerY - self->mPos.y);
            if (direction.x * direction.x + direction.y * direction.y <= lbl_8053F0D0 * lbl_80539D44[0]) {
                Vec2f_set(&direction, lbl_8053F0D8, lbl_8053F0C8);
            }
            if (!(direction.x * direction.x + direction.y * direction.y <= lbl_8053F0D0 * lbl_80539D44[0])) {
                f32 scale = lengthSquared(direction.x, direction.y);

                scale = invSqrt(scale);
                direction.x *= scale;
                direction.y *= scale;
            }
            direction.x *= lbl_8053F128;
            direction.y *= lbl_8053F128;
            out->x = self->mPos.x;
            out->y = self->mPos.y;
            out->x += direction.x;
            out->y += direction.y;
        }
    }
    return found;
}

void fn_801D5B70(UnkActor* self) {
    if (self->unk_0x24C >= self->unk_0x250) {
        if (fn_801CD2F8(self->mLayer)) {
            if (self->unk_0x5D0 == 0) {
                fn_801D5D84(self, 21);
            } else if (UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) < lbl_8053F120 &&
                       getPosTowardsPlayer(self, &self->unk_0x5C4)) {
                fn_801D5D84(self, 17);
            } else {
                fn_801D5D84(self, 15);
            }
        } else if (self->unk_0x5D0 == 0) {
            if (self->unk_0x108 <= 12) {
                fn_801D5D84(self, 12);
            } else {
                fn_801D5D84(self, 23);
            }
        } else {
            fn_801D5D84(self, 12);
        }
    }
}
