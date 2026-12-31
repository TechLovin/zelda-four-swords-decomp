/* Functions from 0x802729F0 to 0x80272B4C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xEF0];
    /* 0x0EF0 */ s32 unk_0xEF0[80];
} UnkPlayer;

static inline BOOL isSlotUsed(UnkPlayer* player, s32 index) {
    return player->unk_0xEF0[index] >= 0;
}

static inline s32 getSlot(UnkPlayer* player, s32 index) {
    return player->unk_0xEF0[index];
}

u8 fn_802729F0(UnkPlayer* player, s32 arg1) {
    s32 i;

    for (i = 0; i < 80; i++) {
        s32 id = player->unk_0xEF0[i];
        if (id < 0) {
            continue;
        }
        if (id == arg1) {
            return TRUE;
        }
    }
    return FALSE;
}
