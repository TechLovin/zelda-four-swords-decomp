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

extern s32 lbl_8053A190;
extern UnkPlayerManager* lbl_8053AC90;
void fn_80254744(UnkPlayer* player);

static inline UnkPlayer* getPlayer(s32 index) {
    if (lbl_8053AC90 == NULL) {
        return NULL;
    }
    return lbl_8053AC90->unk_0x4[index];
}

void fn_8023F78C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_80254744(getPlayer(i));
    }
    lbl_8053A190 = -1;
}
