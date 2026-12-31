// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;

void fn_80264998(UnkPlayer* player);

static inline BOOL isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

static inline UnkPlayer* getPlayer(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return NULL;
    }
    return lbl_8053AC90->unk_0x4[index];
}

void fn_8023F2BC(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (!isPlayerBitSet(i)) {
            fn_80264998(getPlayer(i));
        }
    }
    for (i = 3; i >= 0; i--) {
        if (isPlayerBitSet(i)) {
            fn_80264998(getPlayer(i));
        }
    }
}
