// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x2C - 0x14];
    /* 0x002C */ Vec3f unk_0x002C;
    /* 0x0038 */ Vec3f unk_0x0038; /* position to go back to */
    /* 0x0044 */ u8 unk_0x0044[0x3B4 - 0x44];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x43E - 0x3B8];
    /* 0x043E */ u8 unk_0x043E;
    /* 0x043F */ u8 unk_0x043F[0x1216 - 0x43F];
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1228 - 0x1217];
    /* 0x1228 */ s32 unk_0x1228; /* frames the player has been stuck */
    /* 0x122C */ u8 unk_0x122C[0x1238 - 0x122C];
    /* 0x1238 */ s32 unk_0x1238;
} UnkPlayer;

extern "C" {
extern const f32 lbl_80540410; /* 0.0f */
extern const f32 lbl_8054041C; /* 0.5f */
extern const f32 lbl_80540420; /* 3.0f */
extern const f32 lbl_80540428;

u8 fn_8022BC38(s32 index, s32 layer, const Vec3f* pos);
u8 fn_80234E30(s32 index);
u8 fn_80234ECC(s32 index);
Vec3f* fn_8023E724(s32 player);     /* the player's position */
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80240808(UnkPlayer* player);  /* has a leader */
u8 fn_80240B84(UnkPlayer* player);
u8 fn_80240D8C(UnkPlayer* player);
u8 fn_80240DAC(UnkPlayer* player);
u8 fn_802413E8(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_8024FEFC(UnkPlayer* player);
u8 fn_80250D30(UnkPlayer* player);
u8 fn_8025197C(UnkPlayer* player, u8 arg1);
u8 fn_80270A8C(UnkPlayer* player);
void fn_8027FA08(UnkPlayer* player, Vec3f* pos); /* where the player should go */
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&other->x;
    f32 z = other->z;

    *(__vec2x32float__*)&self->x = xy;
    self->z = z;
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

static inline f32 sqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540410) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_8054041C * guess * (lbl_80540420 - x * (guess * guess)));
}

/* distance on the ground, height ignored */
static inline f32 getDistance(const Vec3f* a, const Vec3f* b) {
    Vec3f difference;

    Vec3f_sub(&difference, a, b);
    return sqrt(difference.x * difference.x + difference.y * difference.y);
}
#pragma cplusplus reset
