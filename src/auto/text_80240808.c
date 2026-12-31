/* Functions from 0x80240808 to 0x80240888, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xD60];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0xD64[0x11F4 - 0xD64];
    /* 0x11F4 */ s32 unk_0x11F4;
    /* 0x11F8 */ u8 unk_0x11F8[0x1224 - 0x11F8];
    /* 0x1224 */ s32 unk_0x1224;
    /* 0x1228 */ u8 unk_0x1228[0x1240 - 0x1228];
    /* 0x1240 */ s32 unk_0x1240; /* state */
    /* 0x1244 */ s32 unk_0x1244;
} UnkPlayer;

BOOL fn_80240808(UnkPlayer* player) {
    return player->unk_0xD60 >= 0;
}

BOOL fn_80240818(UnkPlayer* player) {
    return player->unk_0x1240 == 0x49 || player->unk_0x1244 == 0x49;
}

BOOL fn_80240840(UnkPlayer* player, s32 arg1) {
    if (player->unk_0x11F4 <= 0) {
        player->unk_0x11F4 = arg1;
        return TRUE;
    }
    return FALSE;
}

u8 fn_80240860(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x436);
}

s32 fn_80240868(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

u8 fn_80240870(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xCFE);
}

void fn_80240878(UnkPlayer* player) {
    player->unk_0x1224++;
}

