// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3A4 - 0x14];
    /* 0x03A4 */ Vec3f mTargetPos;
    /* 0x03B0 */ u8 unk_0x3B0[0x3B4 - 0x3B0];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3F8 - 0x3B8];
    /* 0x03F8 */ u8 unk_0x3F8; /* animation timer */
    /* 0x03F9 */ u8 unk_0x3F9; /* animation frame */
    /* 0x03FA */ u8 unk_0x3FA[0x3FC - 0x3FA];
    /* 0x03FC */ u8 unk_0x3FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x3FD[0xBEC - 0x3FD];
    /* 0x0BEC */ void* unk_0xBEC;
    /* 0x0BF0 */ u8 unk_0xBF0[0xCB0 - 0xBF0];
    /* 0x0CB0 */ Vec3f unk_0xCB0;
    /* 0x0CBC */ u8 unk_0xCBC[0xCD4 - 0xCBC];
    /* 0x0CD4 */ Vec3f unk_0xCD4;
    /* 0x0CE0 */ u8 unk_0xCE0[0xCE4 - 0xCE0];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0xCEB - 0xCE8];
    /* 0x0CEB */ u8 unk_0xCEB;
    /* 0x0CEC */ u8 unk_0xCEC;
    /* 0x0CED */ u8 unk_0xCED[0xCF4 - 0xCED];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern f32 lbl_80539D44[]; // __float_epsilon
extern const f32 lbl_80540614; /* 32.0f */
extern const f32 lbl_80540648; /* 0.5f */

void fn_80241454(UnkPlayer* player, s8 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025F684(UnkPlayer* player);
void fn_8026152C(UnkPlayer* player, u8 isSlow);
void fn_80265D68(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
void fn_8027E5BC(UnkPlayer* player, f32 speed); /* moves towards mTargetPos */
void fn_8027EE84(UnkPlayer* player);
void fn_8030BD3C(void* arg0, s32 arg1);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_subFrom(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x - *(const __vec2x32float__*)&other->x;
    self->z -= other->z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f diff;

    Vec3f_copy(&diff, a);
    Vec3f_subFrom(&diff, b);
    Vec3f_copy(dst, &diff);
}

static inline f32 Vec3f_lengthSq(const Vec3f* self) {
    return self->x * self->x + self->y * self->y + self->z * self->z;
}

static inline u8 Vec3f_isZero(const Vec3f* self) {
    return Vec3f_lengthSq(self) <= lbl_80540614 * lbl_80539D44[0];
}

void fn_802948C0(UnkPlayer* player) {
    Vec3f diff;

    fn_8027E5BC(player, lbl_80540648);
    player->unk_0x3FC++;
    Vec3f_sub(&diff, &player->mTargetPos, &player->mPos);
    if (Vec3f_lengthSq(&diff) <= lbl_80540614 * lbl_80539D44[0] || player->unk_0x3FC >= 50) {
        if (player->mLayer < 8) {
            Vec3f_copy(&player->unk_0xCB0, &player->mPos);
        }
        player->unk_0x124D = 0;
        if (fn_80251AEC(player, 0x1D)) {
            fn_80241454(player, 0);
            player->mLayer = player->unk_0xCE4;
            Vec3f_copy(&player->mPos, &player->unk_0xCD4);
            fn_8030BD3C(player->unk_0xBEC, player->mIndex);
        }
    } else if (player->unk_0xCF4 == 2) {
        fn_80265D68(player);
    }

    if (player->unk_0xCF4 == 2) {
        fn_80268B3C(player);
    }

    if (player->unk_0xCEB == 1) {
        player->unk_0x3F8++;
        if (player->unk_0x3F8 >= 24) {
            player->unk_0x3F8 = 0;
        }
        player->unk_0x3F9 = player->unk_0x3F8 / 6;
    } else if (player->unk_0xCEC == 1) {
        player->unk_0x3F8++;
        if (player->unk_0x3F8 >= 19) {
            player->unk_0x3F8 = 0;
        }
        if (player->unk_0x3F8 < 7) {
            player->unk_0x3F9 = 0;
        } else if (player->unk_0x3F8 < 12) {
            player->unk_0x3F9 = 1;
        } else {
            player->unk_0x3F9 = 2;
        }
    } else if (fn_8025F684(player)) {
        fn_8026152C(player, 0);
    } else {
        fn_8027EE84(player);
    }
}
