// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2C4 - 0x14];
    /* 0x02C4 */ Vec3f unk_0x2C4;
    /* 0x02D0 */ u8 unk_0x2D0[0x34C - 0x2D0];
    /* 0x034C */ f32 unk_0x34C;
    /* 0x0350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x43F - 0x3B8];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440;
    /* 0x0441 */ u8 unk_0x441;
    /* 0x0442 */ u8 unk_0x442[0x444 - 0x442];
    /* 0x0444 */ f32 unk_0x444;
    /* 0x0448 */ u8 unk_0x448[0xCE8 - 0x448];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xCF4 - 0xCE9];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 unk_0xCF8[0x1244 - 0xCF8];
    /* 0x1244 */ s32 unk_0x1244;
} UnkPlayer;

extern const f32 lbl_80540360;
extern const f32 lbl_80540390;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
s32 fn_8022F3DC(s32 player);            /* leader of a player, -1 if none */
void fn_802384BC(s32 index);
u8 fn_80240808(UnkPlayer* player); /* has a leader */
s32 fn_802486A0(UnkPlayer* player);
void fn_8024BAEC(UnkPlayer* player);

void fn_80283D2C(UnkPlayer* player) {
    s32 index;
    s32 leader;
    s32 i;

    if (player->unk_0x440) {
        player->unk_0x2C4.x = player->mPos.x;
        player->unk_0x2C4.y = player->mPos.y;
        player->unk_0x2C4.z = player->mPos.z;
    }

    if (player->unk_0xCF4 != 0x24) {
        player->unk_0xCE8 = 0;
        if (!player->unk_0x43F) {
            if (fn_802486A0(player) != 4 && !fn_80240808(player)) {
                for (i = 0; i < 4; i++) {
                    index = player->unk_0x4;
                    leader = fn_8022F3DC(i);
                    if (leader == index) {
                        fn_802384BC(i);
                    }
                }
            }
            if (fn_8022461C(&player->mPos, player->mLayer) == 0xD) {
                fn_8013CC50(player->mLayer, &player->mPos, 0x3D0, 0, -1, NULL, NULL, 1, lbl_80540390);
            }
        } else if (player->unk_0x1244 != 0x1B) {
            player->unk_0x43F = 0;
            player->unk_0x440 = 0;
            player->unk_0x444 = lbl_80540360;
        } else {
            player->unk_0x444 = player->unk_0x34C;
        }
    }

    player->unk_0x441 = 0;
    fn_8024BAEC(player);
}
