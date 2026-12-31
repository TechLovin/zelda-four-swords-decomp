// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ u8 unk_0x8[0xB7A - 0x8];
    /* 0x0B7A */ u8 unk_0xB7A;
    /* 0x0B7B */ u8 unk_0xB7B;
    /* 0x0B7C */ u8 unk_0xB7C[0xB90 - 0xB7C];
    /* 0x0B90 */ f32 unk_0xB90;
    /* 0x0B94 */ u8 unk_0xB94[0xBF8 - 0xB94];
    /* 0x0BF8 */ s32 unk_0xBF8; /* upper limit of unk_0xBFC */
    /* 0x0BFC */ s32 unk_0xBFC;
    /* 0x0C00 */ u8 unk_0xC00[0xC04 - 0xC00];
    /* 0x0C04 */ s32 unk_0xC04;
    /* 0x0C08 */ s32 unk_0xC08;
    /* 0x0C0C */ s32 unk_0xC0C;
    /* 0x0C10 */ s32 unk_0xC10;
    /* 0x0C14 */ s32 unk_0xC14;
    /* 0x0C18 */ s32 unk_0xC18;
    /* 0x0C1C */ s32 unk_0xC1C[13];
    /* 0x0C50 */ s32 unk_0xC50[12];
    /* 0x0C80 */ u8 unk_0xC80[0xD60 - 0xC80];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x0[0x48];
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ s32 unk_0x4C;
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const f32 lbl_80540034; /* 0.0f */
extern const f32 lbl_80540098; /* 85.333336f */

UnkScene* fn_802D6A9C(void);
s32 fn_804033D4(s32 index);
s32 fn_8040305C(s32 index);

void fn_802544B0(UnkPlayer* player) {
    int i;

    player->unk_0xC10 = fn_802D6A9C()->unk_0x48;
    player->unk_0xC14 = fn_802D6A9C()->unk_0x4C;
    player->unk_0xC18 = 1;
    player->unk_0xB7A = 0;
    player->unk_0xB7B = 0;
    if (lbl_8053AAF8->unk_0x7F != 0) {
        if (player->unk_0xD60 >= 0) {
            player->unk_0xBF8 = 0x10;
        } else {
            player->unk_0xBF8 = fn_8040305C(fn_804033D4(player->unk_0x4)) * 4;
        }
    } else {
        player->unk_0xBF8 = fn_8040305C(fn_804033D4(player->unk_0x4)) * 4;
    }
    if (lbl_8053AAF8->unk_0x7F != 0) {
        player->unk_0xB90 = lbl_80540034;
    } else {
        player->unk_0xB90 = lbl_80540098;
    }
    player->unk_0xC08 = 0x180;
    player->unk_0xC0C = 0x180;
    player->unk_0xBFC = player->unk_0xBF8 - 4;
    if (lbl_8053AAF8->unk_0x7F != 0) {
        if (player->unk_0xD60 >= 0) {
            player->unk_0xC04 = 0;
        } else {
            player->unk_0xC04 = 0;
        }
    } else {
        player->unk_0xC04 = 0;
    }
    for (i = 0; i < 13; i++) {
        player->unk_0xC1C[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        player->unk_0xC50[i] = 0;
    }
}
