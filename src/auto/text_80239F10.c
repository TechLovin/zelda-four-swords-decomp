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
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x82 - 0x80];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8; // size unknown here

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkPlayerManager* lbl_8053AC90;

u8 fn_802413E8(UnkPlayer* player);
u8 fn_8024BBB0(UnkPlayer* player);
u8 fn_80270A04(UnkPlayer* player);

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

static inline u8 callPlayer_802413E8(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_802413E8(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 callPlayer_8024BBB0(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_8024BBB0(lbl_8053AC90->unk_0x4[index]);
}

static inline u8 callPlayer_80270A04(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 1;
    }
    if (!isPlayerActive(index)) {
        return 1;
    }
    return fn_80270A04(lbl_8053AC90->unk_0x4[index]);
}

BOOL fn_80239F10(void) {
    s32 count;
    s32 i;

    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (lbl_8053AAF8->unk_0x7F) {
        return FALSE;
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        if (isPlayerActive(i) && (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
            if (callPlayer_802413E8(i)) {
                return FALSE;
            }
            if (callPlayer_8024BBB0(i)) {
                return FALSE;
            }
            if (!callPlayer_80270A04(i)) {
                count++;
            }
        }
    }
    return count <= 1;
}
