/* Functions from 0x802729F0 to 0x80272B4C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xEF0];
    /* 0x0EF0 */ s32 unk_0xEF0[80];
} UnkPlayer;


#pragma exceptions on
u8 fn_802729F0(UnkPlayer* player, s32 arg1) {
    s32 i;

    for (i = 0; i < 80; i++) {
        s32* slot = &player->unk_0xEF0[i];
        if (*slot >= 0 && *slot == arg1) {
            return TRUE;
        }
    }
    return FALSE;
}
