/* Functions from 0x80240628 to 0x8024064C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0xD60 - 0x8];
    /* 0x0D60 */ s32 mLeader; /* player index, negative if none */
} UnkPlayer;

s32 fn_80240628(UnkPlayer* player) {
    if (player->mLeader >= 0) {
        return player->mLeader;
    }
    return player->mIndex;
}

s32 fn_80240644(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xD60);
}
