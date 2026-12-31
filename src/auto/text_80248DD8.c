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
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0xCFE - 0x14];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0xD64[0x1214 - 0xD64];
    /* 0x1214 */ u8 unk_0x1214;
    /* 0x1215 */ u8 unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217;
    /* 0x1218 */ u8 unk_0x1218[0x1224 - 0x1218];
    /* 0x1224 */ s32 unk_0x1224;
    /* 0x1228 */ u8 unk_0x1228[0x1244 - 0x1228];
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
    /* 0x1248 */ s32 unk_0x1248;
    /* 0x124C */ u8 unk_0x124C;
} UnkPlayer;

Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_80251BFC(UnkPlayer* player, s32 state);

static inline void UnkPlayer_requestState(UnkPlayer* player, s32 state) {
    if (fn_80251BFC(player, state)) {
        player->unk_0x1244 = state;
        player->unk_0x124C = 1;
        if (player->unk_0xD60 < 0 && player->unk_0xCFE == 1 && player->unk_0x1244 != 0) {
            player->unk_0xCFE = 0;
        }
    }
}

void fn_80248DD8(UnkPlayer* player) {
    player->unk_0x1214 = 1;
    if (player->unk_0xD60 >= 0) {
        Vec3f* pos;

        player->unk_0x1215 = 1;
        pos = fn_8023E724(player->unk_0xD60);
        player->mPos.x = pos->x;
        player->mPos.y = pos->y;
        player->mPos.z = pos->z;
        UnkPlayer_requestState(player, 3);
    }
    player->unk_0x1224 = 0;
    player->unk_0x1217 = 0;
}
