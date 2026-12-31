// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ u8 pad_0x0[0x4];
    /* 0x04 */ UnkPlayer* unk_0x4[4];
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

void fn_8024CAC8(UnkPlayer* player, s32 arg1, s32 arg2, u8 arg3, u8 arg4);
#pragma exceptions on
void fn_8022FE80(s32 index, s32 arg1, s32 arg2, u8 arg3, u8 arg4) {
    if (lbl_8053AC90 != NULL) {
        fn_8024CAC8(lbl_8053AC90->unk_0x4[index], arg1, arg2, arg3, arg4);
    }
}
