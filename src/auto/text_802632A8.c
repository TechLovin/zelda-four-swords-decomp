// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* same object as in text_8025EFFC.c */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4; // position of the carried actor
    /* 0x0300 */ u8 unk_0x300[0x35C - 0x300];
    /* 0x035C */ Vec3f unk_0x35C;
    /* 0x0368 */ u8 unk_0x368[0x3DC - 0x368];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3FC - 0x3E0];
    /* 0x03FC */ u8 unk_0x3FC; // animation timer
    /* 0x03FD */ u8 unk_0x3FD; // animation frame
    /* 0x03FE */ u8 unk_0x3FE[0xD64 - 0x3FE];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 unk_0xD68; // actor id
    /* 0x0D6C */ u32 mActorName;
    /* 0x0D70 */ s32 unk_0xD70; // player index, 0-3 when valid
    /* 0x0D74 */ s32 unk_0xD74;
} UnkPlayer;

extern f32 lbl_80539D44[];          // __float_epsilon
extern const Vec3f lbl_8046B580[];  // offsets of the carried actor, 5 frames for each direction
extern const f32 lbl_80540150;      /* 0.0f */
extern const f32 lbl_80540178;      /* 0.5f */
extern const f32 lbl_8054017C;      /* 32.0f */
extern const f32 lbl_80540188;      /* 1.0f */
extern const f32 lbl_805401B4;      /* 3.0f */
extern const f32 lbl_805401E0;      /* -1.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */
void fn_801F3708(void* actor, const Vec3f* velocity);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void);                      /* actor manager */
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025EB18(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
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

static inline u8 UnkPlayer_isUnk0xD64Set(UnkPlayer* player) {
    return player->unk_0xD64 == 1;
}

/* carries another player */
static inline u8 UnkPlayer_isCarryingPlayer(UnkPlayer* player) {
    if (UnkPlayer_isUnk0xD64Set(player) == TRUE && player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}

static inline void UnkPlayer_resetCarried(UnkPlayer* player) {
    player->unk_0xD70 = -1;
    player->unk_0xD68 = -1;
    player->unk_0xD64 = 0;
    player->mActorName = 'NULL';
    player->unk_0xD74 = 3;
}
