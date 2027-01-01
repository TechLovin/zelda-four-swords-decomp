// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    u8 unk_0x0[0xCAC];
    u8 unk_0xCAC;
} UnkPlayer;

typedef struct UnkPlayerManager {
    s32 unk_0x0;
    UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;
s32 fn_8022EA0C(s32 index);
u8 fn_80240670(UnkPlayer* player);
u8 fn_8024BBB0(UnkPlayer* player);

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

/* Inlined copy of fn_8022F478 */
static inline u8 checkPlayer80240670(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 1;
    }
    return fn_80240670(lbl_8053AC90->unk_0x4[index]);
}

/* Inlined copy of fn_8022D75C */
static inline u8 checkPlayer8024BBB0(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    return fn_8024BBB0(lbl_8053AC90->unk_0x4[index]);
}

u8 fn_8022D534(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    if (!isPlayerActive(index)) {
        return 0;
    }
    if (checkPlayer80240670(index)) {
        return checkPlayer8024BBB0(fn_8022EA0C(index));
    }
    return checkPlayer8024BBB0(index);
}
