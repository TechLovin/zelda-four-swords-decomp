// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4; /* layer */
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 unk_0x3E0[0x458 - 0x3E0];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x464 - 0x459];
    /* 0x0464 */ s32 unk_0x464; /* countdown timer */
    /* 0x0468 */ u8 unk_0x468[0x11E4 - 0x468];
    /* 0x11E4 */ s32 unk_0x11E4;
    /* 0x11E8 */ u8 unk_0x11E8[0x132C - 0x11E8];
    /* 0x132C */ JPABaseEmitter* unk_0x132C;
    /* 0x1330 */ u8 unk_0x1330[0x135C - 0x1330]; /* passed along with the unk_0x132C emitter */
    /* 0x135C */ JPABaseEmitter* unk_0x135C;
} UnkPlayer;

extern const f32 lbl_80540288; /* 1.0f */

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

void fn_80279CFC(UnkPlayer* player) {
    player->unk_0x464 = 60;
    player->unk_0x458 = 0;

    if (player->unk_0x11E4 == 7 || player->unk_0x11E4 == 8 || player->unk_0x11E4 == 9 || player->unk_0x11E4 == 0x1C) {
        if (player->unk_0x135C == NULL) {
            switch (player->unk_0x3DC) {
                case 0:
                    player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x248, 0, 0, NULL, NULL, 1, lbl_80540288);
                    break;
                case 1:
                    player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x247, 0, 0, NULL, NULL, 1, lbl_80540288);
                    break;
                case 2:
                    player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x246, 0, -1, NULL, NULL, 1, lbl_80540288);
                    break;
                case 3:
                    player->unk_0x135C = fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x249, 0, 0, NULL, NULL, 1, lbl_80540288);
                    break;
            }
        }
        if (player->unk_0x132C == NULL) {
            switch (player->unk_0x3DC) {
                case 0:
                    player->unk_0x132C =
                        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x244, 0, 0, NULL, player->unk_0x1330, 1, lbl_80540288);
                    break;
                case 1:
                    player->unk_0x132C =
                        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x243, 0, 0, NULL, player->unk_0x1330, 1, lbl_80540288);
                    break;
                case 2:
                    player->unk_0x132C =
                        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x242, 0, -1, NULL, player->unk_0x1330, 1, lbl_80540288);
                    break;
                case 3:
                    player->unk_0x132C =
                        fn_8013CC50(player->unk_0x3B4, &player->mPos, 0x245, 0, 0, NULL, player->unk_0x1330, 1, lbl_80540288);
                    break;
            }
        }
        fn_8024F0E8(player, 0x10014);
        fn_8024F0E8(player, 0x2004C);
    } else if (player->unk_0x11E4 == 3) {
        fn_8024F0E8(player, 0x10016);
        fn_8024F0E8(player, 0x2004D);
    } else {
        fn_8024F0E8(player, 0x10004);
    }
}
