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
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0xB9A - 0x3B8];
    /* 0x0B9A */ u8 unk_0xB9A;
    /* 0x0B9B */ u8 unk_0x0B9B[0xB9D - 0xB9B];
    /* 0x0B9D */ u8 unk_0xB9D;
    /* 0x0B9E */ u8 unk_0x0B9E[0xCF0 - 0xB9E];
    /* 0x0CF0 */ u8 unk_0xCF0;
    /* 0x0CF1 */ u8 unk_0x0CF1[0xCFE - 0xCF1];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0x0CFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 unk_0x0D64[0x1240 - 0xD64];
    /* 0x1240 */ s32 unk_0x1240; /* state */
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_80540034; // 0.0f
extern const f32 lbl_80540044; // 0.5f
extern const f32 lbl_80540048; // 3.0f
extern const f32 lbl_8054004C;
extern const f32 lbl_80540068;
extern const f32 lbl_8054006C;

u8 fn_8022B244(void);
u8 fn_8022E438(s32 index, s32 otherIndex);
s32 fn_8023725C(s32 index);
Vec3f* fn_8023A478(s32 player);
u8 fn_8023A51C(s32 player);
s32 fn_8023DE58(s32 player); /* the player's layer */
u8 fn_80251BFC(UnkPlayer* player, s32 state);
u8 fn_80270C88(UnkPlayer* player);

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

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_80540034) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (lbl_80540044 * guess * (lbl_80540048 - x * (guess * guess)));
}

static inline u8 setNextState(UnkPlayer* player, s32 state) {
    if (!fn_80251BFC(player, state)) {
        return FALSE;
    }
    player->unk_0x1244 = state;
    player->unk_0x124C = 1;
    player->unk_0x124D = 1;
    if (player->unk_0xD60 < 0 && player->unk_0xCFE == 1 && player->unk_0x1244 != 0) {
        player->unk_0xCFE = 0;
    }
    return TRUE;
}
