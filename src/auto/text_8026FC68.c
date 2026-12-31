/* Functions from 0x8026FC68 to 0x8026FD14, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ u8 unk_0x8[0x3D4];
    /* 0x3DC */ s32 unk_0x3DC;
    /* 0x3E0 */ u8 unk_0x3E0[0x88];
    /* 0x468 */ s32 unk_0x468;
    /* 0x46C */ u8 unk_0x46C[0x154];
    /* 0x5C0 */ u8 unk_0x5C0[0x5DA];
    /* 0xB9A */ u8 unk_0xB9A;
    /* 0xB9B */ u8 unk_0xB9B;
    /* 0xB9C */ u8 unk_0xB9C;
    /* 0xB9D */ u8 unk_0xB9D;
    /* 0xB9E */ u8 unk_0xB9E[0xE6];
    /* 0xC84 */ f32 unk_0xC84;
    /* 0xC88 */ f32 unk_0xC88;
    /* 0xC8C */ f32 unk_0xC8C;
    /* 0xC90 */ u8 unk_0xC90[0xC];
    /* 0xC9C */ s32 unk_0xC9C;
} UnkPlayer;

extern const f32 lbl_80540288; /* 1.0f */

s32 fn_8026FC68(UnkPlayer* player) {
    if (player->unk_0xB9C != 0) {
        return player->unk_0x3DC;
    }
    return -1;
}

u8 fn_8026FC84(UnkPlayer* player) {
    return player->unk_0xB9B;
}

void fn_8026FC8C(UnkPlayer* player) {
    player->unk_0xC9C = 0;
    player->unk_0xC84 = lbl_80540288;
    player->unk_0xC88 = lbl_80540288;
    player->unk_0xC8C = lbl_80540288;
    player->unk_0x468 = 10;
}

BOOL fn_8026FCB0(UnkPlayer* player) {
    return player->unk_0xC9C != 0;
}

void* fn_8026FCC4(UnkPlayer* player) {
    if (player->unk_0xB9A != 0) {
        return player->unk_0x5C0;
    }
    return player->unk_0x8;
}

BOOL fn_8026FCE0(UnkPlayer* player) {
    BOOL result = FALSE;

    if (player->unk_0xB9A != 0 || player->unk_0xB9C != 0 || player->unk_0xB9D != 0) {
        result = TRUE;
    }
    return result;
}

