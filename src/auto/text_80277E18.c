// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4; // layer
    /* 0x03B8 */ u8 unk_0x3B8[0xD30 - 0x3B8];
    /* 0x0D30 */ s32 unk_0xD30;
    /* 0x0D34 */ u8 unk_0xD34;
    /* 0x0D35 */ u8 unk_0xD35;
    /* 0x0D36 */ u8 unk_0xD36[0x124D - 0xD36];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_80540288; /* 1.0f */

s32 fn_80241544(UnkPlayer* player);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_80277E18(UnkPlayer* player) {
    player->unk_0x124D = 1;
    player->unk_0xD30 = 0;
    if (player->unk_0xD35 == 0) {
        if (fn_80241544(player) <= 1) {
            fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x3AE, 1, 1, NULL, NULL, 1, lbl_80540288);
        } else {
            fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x3AF, 1, 1, NULL, NULL, 1, lbl_80540288);
        }
    }
}
