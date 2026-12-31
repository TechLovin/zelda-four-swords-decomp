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
extern void* lbl_8053AF80;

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

void fn_802422D0(UnkPlayer* player);
void fn_80457F6C(void* self);

void fn_80231368(void) {
    s32 i;

    if (lbl_8053AC90 != NULL) {
        for (i = 0; i < 4; i++) {
            if (isPlayerActive(i)) {
                fn_802422D0(lbl_8053AC90->unk_0x4[i]);
            }
        }
        fn_80457F6C(lbl_8053AF80);
    }
}
