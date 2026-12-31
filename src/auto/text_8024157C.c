/* Functions from 0x8024157C to 0x802415CC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; // player index
    /* 0x0008 */ u8 unk_0x8[0xC10 - 0x8];
    /* 0x0C10 */ s32 unk_0xC10;
    /* 0x0C14 */ s32 unk_0xC14;
} UnkPlayer;

typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x0[0x255];
    /* 0x255 */ u8 unk_0x255; // one bit per player
} UnkClass_8053AED0;

extern UnkClass_8053AED0* lbl_8053AED0;

BOOL fn_8024157C(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xC10 == 0 || (arg1 >= 2 && player->unk_0xC10 == 2)) {
        return FALSE;
    }
    player->unk_0xC14 = arg1;
    lbl_8053AED0->unk_0x255 |= (u8)(1 << player->unk_0x4);
    return TRUE;
}
