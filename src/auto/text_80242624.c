// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x374];
    /* 0x0374 */ Vec3f unk_0x374;
    /* 0x0380 */ u8 unk_0x0380[0xCFE - 0x380];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0x0CFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 unk_0x0D64[0x1244 - 0xD64];
    /* 0x1244 */ s32 unk_0x1244;
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

u8 fn_80251BFC(UnkPlayer* player, s32 state);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

s32 fn_80242624(UnkPlayer* __restrict player, const Vec3f* __restrict pos) {
    if (setNextState(player, 0x4D)) {
        player->unk_0x374.x = pos->x;
        player->unk_0x374.y = pos->y;
        player->unk_0x374.z = pos->z;
        return TRUE;
    }
    return FALSE;
}
