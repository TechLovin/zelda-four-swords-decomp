/* Functions from 0x802517E4 to 0x80251AEC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0x48];
    /* 0x48 */ u8 unk_0x48[8];
    /* 0x50 */ u8 unk_0x50[0xB4 - 0x50];
    /* 0xB4 */ u8 unk_0xB4;
} UnkBF0;

typedef struct Player {
    /* 0x000 */ u8 unk_0x0[0xBF0];
    /* 0xBF0 */ UnkBF0* unk_0xBF0;
    /* 0xBF4 */ u8 unk_0xBF4[0x1240 - 0xBF4];
    /* 0x1240 */ s32 unk_0x1240; // state
} Player;

u8 fn_802517E4(Player* player) {
    return player->unk_0x1240 == 0x1A;
}

BOOL fn_802517F8(Player* player, u8 arg1) {
    UnkBF0* temp = player->unk_0xBF0;

    if (temp->unk_0x48[1] == 1) {
        return TRUE;
    }
    if (temp->unk_0x48[0] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[4] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[5] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[6] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[7] == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_802518AC(Player* player, u8 arg1) {
    UnkBF0* temp = player->unk_0xBF0;

    if (temp->unk_0x48[2] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[4] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[5] == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_8025190C(Player* player, u8 arg1) {
    UnkBF0* temp = player->unk_0xBF0;

    if (temp->unk_0x48[3] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[6] == 1) {
        return TRUE;
    }
    if (arg1 == 1 && temp->unk_0x48[7] == 1) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_8025196C(Player* player, int index) {
    return player->unk_0xBF0->unk_0x48[index];
}

BOOL fn_8025197C(Player* player, u8 arg1) {
    int i;
    UnkBF0* temp = player->unk_0xBF0;

    for (i = 0; i < 8; i++) {
        if (arg1 == 0 && i >= 4) {
            return FALSE;
        }
        if (temp->unk_0xB4 == 1 && (i == 2 || i == 4 || i == 5)) {
            continue;
        }
        if (temp->unk_0x48[i] == 1) {
            return TRUE;
        }
    }
    return FALSE;
}

