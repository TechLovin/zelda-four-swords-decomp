// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x10];
    /* 0x0010 */ f32 unk_0x10;
    /* 0x0014 */ u8 unk_0x14[0xD64 - 0x14];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 unk_0xD68;
    /* 0x0D6C */ u8 unk_0xD6C[0xD70 - 0xD6C];
    /* 0x0D70 */ s32 unk_0xD70;
    /* 0x0D74 */ u8 unk_0xD74[0xD88 - 0xD74];
    /* 0x0D88 */ s32 unk_0xD88;
} UnkPlayer;

extern const f32 lbl_80540150; /* 0.0f */

u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80241230(UnkPlayer* player);
u8 fn_802412A4(UnkPlayer* player);
u8 fn_802413E8(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_8024BBB0(UnkPlayer* player);
u8 fn_80270A8C(UnkPlayer* player);

static inline u8 UnkPlayer_isUnk0xD64Set(UnkPlayer* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 UnkPlayer_isUnk0xD68Set(UnkPlayer* player) {
    if (((player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) || player->unk_0xD68 >= 0) && player->unk_0xD64 == 0) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_8025F2CC(UnkPlayer* player) {
    u8 isSet;

    if (fn_80270A8C(player)) {
        return FALSE;
    }
    isSet = UnkPlayer_isUnk0xD64Set(player);
    if (isSet) {
        return FALSE;
    }
    isSet = UnkPlayer_isUnk0xD68Set(player);
    if (isSet) {
        return FALSE;
    }
    if (fn_8024BBB0(player)) {
        return FALSE;
    }
    if (fn_80241230(player)) {
        return FALSE;
    }
    if (fn_802412A4(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (player->unk_0x10 > lbl_80540150) {
        return FALSE;
    }
    if (player->unk_0xD88 < 0 && fn_80240808(player) && fn_802486A0(player) == 5) {
        return FALSE;
    }
    return TRUE;
}
