// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x464];
    /* 0x0464 */ s32 unk_0x464; /* countdown timer */
    /* 0x0468 */ s32 unk_0x468;
    /* 0x046C */ u8 unk_0x46C[0xCE8 - 0x46C];
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 unk_0xCE9[0xCEE - 0xCE9];
    /* 0x0CEE */ u8 unk_0xCEE;
    /* 0x0CEF */ u8 unk_0xCEF;
    /* 0x0CF0 */ u8 unk_0xCF0;
    /* 0x0CF1 */ u8 unk_0xCF1[0xD2D - 0xCF1];
    /* 0x0D2D */ u8 unk_0xD2D;
    /* 0x0D2E */ u8 unk_0xD2E[0x1215 - 0xD2E];
    /* 0x1215 */ u8 unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1240 - 0x1217];
    /* 0x1240 */ s32 unk_0x1240; /* state */
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
} UnkPlayer;

u8 fn_802412CC(UnkPlayer* player);
u8 fn_802411D8(UnkPlayer* player);
u8 fn_80240808(UnkPlayer* player); // has a leader
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80247BD4(UnkPlayer* player);

static inline u8 get_0xCE8(UnkPlayer* player) {
    return player->unk_0xCE8;
}

static inline u8 isState33Or34(UnkPlayer* player) {
    if (player->unk_0x1244 == 0x33 || player->unk_0x1240 == 0x33 || player->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 isState34(UnkPlayer* player) {
    if (player->unk_0xD2D != 0 || player->unk_0x1244 == 0x34 || player->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_80270ABC(UnkPlayer* player) {
    if (player->unk_0xCE8 == TRUE) {
        return TRUE;
    }
    if (player->unk_0xCEE == TRUE) {
        return TRUE;
    }
    if (player->unk_0x1216 != 0) {
        return TRUE;
    }
    if (player->unk_0x1215 != 0) {
        return TRUE;
    }
    if (player->unk_0xCF0 == TRUE) {
        return TRUE;
    }
    if (fn_802412CC(player) == TRUE) {
        return TRUE;
    }
    if (fn_802411D8(player) == TRUE) {
        return TRUE;
    }
    if (isState33Or34(player)) {
        return TRUE;
    }
    if (isState34(player)) {
        return TRUE;
    }
    if (fn_80240808(player) && fn_802486A0(player) == 5) {
        return TRUE;
    }
    if (player->unk_0x1240 == 1) {
        return TRUE;
    }
    if (player->unk_0x1240 == 0x19 || player->unk_0x1244 == 0x19) {
        return TRUE;
    }
    if (fn_80247BD4(player) > 0) {
        return TRUE;
    }
    if (player->unk_0x468 > 0) {
        return TRUE;
    }
    return player->unk_0x464 > 0;
}
