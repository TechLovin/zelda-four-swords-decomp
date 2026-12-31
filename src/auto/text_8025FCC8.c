/* Functions from 0x8025FCC8 to 0x8025FDD0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer_8025FCC8 {
    /* 0x0000 */ u8 pad_0x0000[0xD64];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 pad_0xD65[0xD6C - 0xD65];
    /* 0x0D6C */ u32 unk_0xD6C; /* four-character code */
    /* 0x0D70 */ s32 unk_0xD70; /* 0-3 when valid */
    /* 0x0D74 */ u8 pad_0xD74[0x1244 - 0xD74];
    /* 0x1244 */ s32 unk_0x1244;
} UnkPlayer_8025FCC8;

static inline u8 isUnkD64Set(UnkPlayer_8025FCC8* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 isUnkD64SetBool(UnkPlayer_8025FCC8* player) {
    u8 isSet = isUnkD64Set(player);
    return isSet != FALSE;
}

static inline u8 isUnkD70Valid(UnkPlayer_8025FCC8* player) {
    if (isUnkD64Set(player) == TRUE && player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_8025FCC8(UnkPlayer_8025FCC8* player) {
    if (player->unk_0x1244 == 0x11 ||
        (player->unk_0x1244 == 0x12 || player->unk_0x1244 == 0x13 || player->unk_0x1244 == 0x14 ||
         player->unk_0x1244 == 0x15 || player->unk_0x1244 == 0x16) ||
        player->unk_0x1244 == 0x18 ||
        (player->unk_0x1244 == 0x1B || player->unk_0x1244 == 0x1C || player->unk_0x1244 == 0x1D) ||
        (isUnkD64SetBool(player) && !isUnkD70Valid(player) &&
         (player->unk_0x1244 == 0x20 || player->unk_0x1244 == 0x21 || player->unk_0x1244 == 0x22 ||
          player->unk_0x1244 == 0x23 || player->unk_0x1244 == 0x24 || player->unk_0x1244 == 0x25)) ||
        (player->unk_0xD6C == 'KEY0' && (player->unk_0x1244 == 0x1E || player->unk_0x1244 == 0x1F)) ||
        (player->unk_0xD64 == 1 && !isUnkD70Valid(player) &&
         (player->unk_0x1244 == 0x4C || player->unk_0x1244 == 0x4D))) {
        return FALSE;
    }
    return TRUE;
}
