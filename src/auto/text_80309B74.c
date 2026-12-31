// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define PLAYER_INDEX_NONE -999

typedef struct UnkStruct_80309B74 {
    /* 0x00 */ u32 unk_0x00;
    /* 0x04 */ u32 unk_0x04[4];
} UnkStruct_80309B74;

extern void* lbl_8053AAF8;

s32 fn_80138A30(void* arg0);

static inline s32 getPlayerIndex(s32 player) {
    if (player == 0) {
        return 0;
    }
    if (player == 1) {
        return 1;
    }
    if (player == 2) {
        return 2;
    }
    if (player == 3) {
        return 3;
    }
    return PLAYER_INDEX_NONE;
}

static inline u32 getPlayerFlags(UnkStruct_80309B74* self, s32 player, u32 mask) {
    s32 index = getPlayerIndex(player);
    if (index == PLAYER_INDEX_NONE) {
        return 0;
    }
    return self->unk_0x04[index] & mask;
}

u32 fn_80309B74(UnkStruct_80309B74* self, u32 mask, s32 count) {
    s32 i;
    s32 num = count == -1 ? fn_80138A30(lbl_8053AAF8) : count;

    for (i = 0; i < num; i++) {
        u32 flags = getPlayerFlags(self, i, mask);
        if (flags != 0) {
            return flags;
        }
    }
    return 0;
}
