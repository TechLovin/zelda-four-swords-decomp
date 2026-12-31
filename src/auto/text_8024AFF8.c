// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 index;
    /* 0x0008 */ u8 unk_0x8[0x434 - 0x8];
    /* 0x0434 */ u8 unk_0x434;
    /* 0x0435 */ u8 unk_0x435[0xCE8 - 0x435];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xCFE - 0xCE9];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0xCFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 unk_0xD64[0x1240 - 0xD64];
    /* 0x1240 */ s32 unk_0x1240; /* current state */
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
    /* 0x1248 */ u8 unk_0x1248[0x124C - 0x1248];
    /* 0x124C */ u8 unk_0x124C;
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

u8 fn_80251BFC(UnkPlayer* player, s32 state);

u8 fn_8024AFF8(UnkPlayer* player) {
    if (player->unk_0xCE8 == 1) {
        return FALSE;
    }
    if (player->unk_0x1240 == 0x49) {
        player->unk_0x124D = 0;
        if (!fn_80251BFC(player, 0)) {
            return FALSE;
        }
        if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << player->index)) && player->unk_0xD60 < 0) {
            player->unk_0x1244 = 1;
        } else if (player->unk_0x434 != 0) {
            if (player->unk_0x1240 == 2) {
                return FALSE;
            }
            player->unk_0x1244 = 2;
        } else {
            player->unk_0x1244 = 0;
        }
        player->unk_0x124C = 1;
        if (player->unk_0xD60 < 0 && player->unk_0xCFE == 1 && player->unk_0x1244 != 0) {
            player->unk_0xCFE = 0;
        }
        return TRUE;
    }
    return FALSE;
}
