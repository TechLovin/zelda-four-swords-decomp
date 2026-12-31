/* Functions from 0x80241618 to 0x802416C4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ u8 unk_0x8[0x464 - 0x8];
    /* 0x0464 */ s32 unk_0x464; /* countdown timer */
    /* 0x0468 */ u8 unk_0x468[0xC10 - 0x468];
    /* 0x0C10 */ s32 unk_0xC10;
    /* 0x0C14 */ s32 unk_0xC14;
} UnkPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x0[0x255];
    /* 0x255 */ u8 unk_0x255; /* one bit per player */
} UnkClass_8053AED0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0;

/* Same code as fn_8024157C, inlined here. */
static inline BOOL setUnkC14(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xC10 == 0 || (arg1 >= 2 && player->unk_0xC10 == 2)) {
        return FALSE;
    }
    player->unk_0xC14 = arg1;
    lbl_8053AED0->unk_0x255 |= (u8)(1 << player->unk_0x4);
    return TRUE;
}

BOOL fn_80241618(UnkPlayer* player, s32 arg1, s32 arg2) {
    player->unk_0xC10 = arg1;
    if (player->unk_0xC10 == 0) {
        player->unk_0xC14 = 0;
    } else {
        setUnkC14(player, arg2);
    }
    if (player->unk_0xC10 != 0) {
        lbl_8053AED0->unk_0x255 |= (u8)(1 << player->unk_0x4);
        if (lbl_8053AAF8->unk_0x7F == 0 && player->unk_0x464 < 60) {
            player->unk_0x464 = 60;
        }
    }
    return TRUE;
}
