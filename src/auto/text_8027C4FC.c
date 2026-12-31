// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x344 - 0x14];
    /* 0x0344 */ Vec3f unk_0x0344;
    /* 0x0350 */ u8 unk_0x0350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x03DC;
    /* 0x03E0 */ u8 unk_0x03E0[0x403 - 0x3E0];
    /* 0x0403 */ u8 unk_0x0403;
    /* 0x0404 */ u8 unk_0x0404;
    /* 0x0405 */ u8 unk_0x0405[0x40C - 0x405];
    /* 0x040C */ s32 unk_0x040C;
    /* 0x0410 */ u8 unk_0x0410[0x458 - 0x410];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 unk_0x0459[0xBF4 - 0x459];
    /* 0x0BF4 */ s32 unk_0x0BF4;
    /* 0x0BF8 */ u8 unk_0x0BF8[0xCAD - 0xBF8];
    /* 0x0CAD */ u8 unk_0x0CAD;
    /* 0x0CAE */ u8 unk_0x0CAE;
    /* 0x0CAF */ u8 unk_0x0CAF;
    /* 0x0CB0 */ u8 unk_0x0CB0[0x12A4 - 0xCB0];
    /* 0x12A4 */ Vec3f unk_0x12A4;
    /* 0x12B0 */ UnkEffect* unk_0x12B0;
    /* 0x12B4 */ UnkEffect* unk_0x12B4;
} UnkPlayer;

extern f32 lbl_80540288;
extern f32 lbl_8054028C;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_80241544(UnkPlayer* player);

static inline void Vec3f_setAll(Vec3f* v, f32 value) {
    v->x = value;
    v->y = value;
    v->z = value;
}

void fn_8027C4FC(UnkPlayer* player) {
    player->unk_0x0BF4 = 2;
    player->unk_0x0458 = 1;
    player->unk_0x0CAE = 0;
    player->unk_0x0CAF = 0;

    if (player->unk_0x0CAD == 0) {
        player->unk_0x0CAD = 1;
        player->unk_0x0403 = 0;
    }

    Vec3f_setAll(&player->unk_0x0344, lbl_8054028C);

    if (player->unk_0x0403 < 0x30) {
        if (player->unk_0x12B0 == NULL) {
            player->unk_0x12B0 = fn_8013CC50(player->mLayer, &player->mPos, 0x26F, 0, 1, NULL, NULL, 1, lbl_80540288);
        }
    } else if (player->unk_0x12B4 == NULL) {
        if (fn_80241544(player) == 2) {
            if (player->unk_0x03DC == 0 || player->unk_0x03DC == 1) {
                player->unk_0x12B4 = fn_8013CC50(player->mLayer, &player->unk_0x12A4, 0x271, 0, -1, NULL, NULL, 1, lbl_80540288);
            } else {
                player->unk_0x12B4 = fn_8013CC50(player->mLayer, &player->unk_0x12A4, 0x273, 0, -1, NULL, NULL, 1, lbl_80540288);
            }
        } else {
            if (player->unk_0x03DC == 0 || player->unk_0x03DC == 1) {
                player->unk_0x12B4 = fn_8013CC50(player->mLayer, &player->unk_0x12A4, 0x270, 0, -1, NULL, NULL, 1, lbl_80540288);
            } else {
                player->unk_0x12B4 = fn_8013CC50(player->mLayer, &player->unk_0x12A4, 0x272, 0, -1, NULL, NULL, 1, lbl_80540288);
            }
        }
    }

    player->unk_0x0404 = 0;
    player->unk_0x040C = 0;
}
