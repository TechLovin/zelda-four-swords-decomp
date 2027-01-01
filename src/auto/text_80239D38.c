// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xCAC];
    /* 0xCAC */ u8 unk_0xCAC;
} UnkPlayer; // size unknown here

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager; // size unknown here

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x82];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8; // size unknown here

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;

u8 fn_80270A58(UnkPlayer* player);
u8 fn_80270A8C(UnkPlayer* player);

static inline u8 isPlayerActive(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    if (index >= 4) {
        return 0;
    }
    if (lbl_8053AC90->unk_0x4[index] == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x4[index]->unk_0xCAC;
}

static inline u8 callPlayer_80270A58(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 1;
    }
    if (!isPlayerActive(index)) {
        return 1;
    }
    return fn_80270A58(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 callPlayer_80270A8C(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 1;
    }
    if (!isPlayerActive(index)) {
        return 1;
    }
    return fn_80270A8C(lbl_8053AC90->unk_0x4[index]);
}

u8 fn_80239D38(void) {
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
            if (callPlayer_80270A58(i)) {
                return 0;
            }
            if (!callPlayer_80270A8C(i)) {
                return 0;
            }
        }
    }
    return 1;
}
