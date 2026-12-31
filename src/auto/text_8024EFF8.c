// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3B4 - 0x8];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0x11EC - 0x3B8];
    /* 0x11EC */ s32 unk_0x11EC; /* controller index */
} UnkPlayer;

extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
u8 fn_8030381C(s32 index);
void fn_803037D4(s32 index, s32 arg1);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_8024EFF8(UnkPlayer* player, u32 arg1) {
    if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(player->unk_0x11EC)) && fn_8030381C(player->mIndex)) {
        if (arg1 == 4) {
            fn_803037D4(player->mIndex, 4);
            return;
        }
        if (arg1 == 9) {
            fn_803037D4(player->mIndex, 5);
            return;
        }
        if (arg1 == 5) {
            fn_803037D4(player->mIndex, 6);
            return;
        }
    }
    if (player->unk_0x3B4 >= 8 && fn_8030381C(player->mIndex) && arg1 == 3) {
        fn_803037D4(player->mIndex, 0xF);
    } else {
        fn_80458880(lbl_8053AF80, arg1, player->mIndex);
    }
}
