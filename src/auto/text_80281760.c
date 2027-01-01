// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mPlayerIdx;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x344 - 0x14];
    /* 0x0344 */ Vec3f unk_0x344;
    /* 0x0350 */ u8 unk_0x350[0x3B4 - 0x350];
    /* 0x03B4 */ s32 unk_0x3B4; /* layer */
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 unk_0x3E0[0x408 - 0x3E0];
    /* 0x0408 */ s32 unk_0x408;
    /* 0x040C */ u8 unk_0x40C[0x458 - 0x40C];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xB28 - 0x459];
    /* 0x0B28 */ s32 unk_0xB28; /* id of the 'FIRE' actor */
    /* 0x0B2C */ u8 unk_0xB2C[0x132C - 0xB2C];
    /* 0x132C */ JPABaseEmitter* unk_0x132C;
    /* 0x1330 */ u8 unk_0x1330[0x135C - 0x1330]; /* passed along with the unk_0x132C emitter */
    /* 0x135C */ JPABaseEmitter* unk_0x135C;
} UnkPlayer;

extern const Vec3f lbl_8046BEA8[4]; /* one for each direction */
extern const f32 lbl_8054036C;      /* 1.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void* fn_801F856C(void); /* actor manager */
/* spawns an actor, returns its id */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_80281760(UnkPlayer* player) {
    const Vec3f* src;
    s32 playerIdx;

    player->unk_0x458 = 0;
    src = &lbl_8046BEA8[player->unk_0x3DC];
    player->unk_0x344.x = src->x;
    player->unk_0x344.y = src->y;
    player->unk_0x344.z = src->z;

    if (player->unk_0x135C == NULL) {
        switch (player->unk_0x3DC) {
            case 0:
                player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x248, 0, 0, NULL, NULL, 1, lbl_8054036C);
                break;
            case 1:
                player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x247, 0, 0, NULL, NULL, 1, lbl_8054036C);
                break;
            case 2:
                player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x246, 0, -1, NULL, NULL, 1, lbl_8054036C);
                break;
            case 3:
                player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x249, 0, 0, NULL, NULL, 1, lbl_8054036C);
                break;
        }
    }
    if (player->unk_0x132C == NULL) {
        switch (player->unk_0x3DC) {
            case 0:
                player->unk_0x132C =
                    fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x244, 0, 0, NULL, player->unk_0x1330, 1, lbl_8054036C);
                break;
            case 1:
                player->unk_0x132C =
                    fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x243, 0, 0, NULL, player->unk_0x1330, 1, lbl_8054036C);
                break;
            case 2:
                player->unk_0x132C =
                    fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x242, 0, -1, NULL, player->unk_0x1330, 1, lbl_8054036C);
                break;
            case 3:
                player->unk_0x132C =
                    fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x245, 0, 0, NULL, player->unk_0x1330, 1, lbl_8054036C);
                break;
        }
    }
    if (player->unk_0xB28 < 0) {
        playerIdx = player->mPlayerIdx;
        player->unk_0xB28 = fn_801F9484(fn_801F856C(), 'FIRE', player->unk_0x3B4, &player->mPos,
                                        ((player->unk_0x3DC & 3) << 4) | 0x180 | (playerIdx & 3), -1, playerIdx);
    }
    player->unk_0x408 = 0;
    fn_8024F0E8(player, 0x10014);
    fn_8024F0E8(player, 0x2004C);
}
