// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* The original object has exception tables (extab/extabindex). */
#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xB90];
    /* 0x0B90 */ f32 unk_0xB90;
} UnkPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern const f32 lbl_805400C4; /* 0.0f */
extern const f32 lbl_805400CC;
extern const f32 lbl_805400D0;
extern const f32 lbl_805400D4;

u8 fn_80270A8C(UnkPlayer* player);
s32 fn_802416C4(UnkPlayer* player);

void fn_802580E0(UnkPlayer* player) {
    f32 target;

    if (fn_80270A8C(player)) {
        target = lbl_805400C4;
    } else if (lbl_8053AAF8->unk_0x7F != 0) {
        if (fn_802416C4(player) == 2) {
            target = lbl_805400CC;
        } else {
            target = lbl_805400C4;
        }
    } else {
        target = lbl_805400D0;
    }

    if (player->unk_0xB90 > target) {
        player->unk_0xB90 -= lbl_805400D4;
        if (player->unk_0xB90 < target) {
            player->unk_0xB90 = target;
        }
    } else if (player->unk_0xB90 < target) {
        player->unk_0xB90 += lbl_805400D4;
        if (player->unk_0xB90 > target) {
            player->unk_0xB90 = target;
        }
    }
}
