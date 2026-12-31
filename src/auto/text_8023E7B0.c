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
extern u8 lbl_804CF460[]; /* returned when there's no active player */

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

void* fn_8024145C(UnkPlayer* player);

void* fn_8023E7B0(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return lbl_804CF460;
    }
    if (isPlayerActive(index)) {
        return fn_8024145C(lbl_8053AC90->unk_0x4[index]);
    }
    return lbl_804CF460;
}
