// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x7E - 0x50];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ u8 unk_0x8[0x11EC - 0x8];
    /* 0x11EC */ s32 unk_0x11EC; /* controller index */
    /* 0x11F0 */ u8 unk_0x11F0[0x13B8 - 0x11F0];
    /* 0x13B8 */ u8 unk_0x13B8; /* toggled with the Z button */
} UnkPlayer;

typedef struct JUTGamePad {
    /* 0x00 */ u8 unk_0x00[0x1C];
    /* 0x1C */ u32 mTrigger; /* buttons pressed this frame */
} JUTGamePad;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8023DE58(s32 player);
s32 fn_8024064C(UnkPlayer* player);
u8 fn_80247534(UnkPlayer* player);
s32 fn_8030AAF4(s32 player);
JUTGamePad* fn_8008E328(s32 port); /* JUTGamePad::getGamePad */

static inline u8 isMode0B(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == 0xB;
}

static inline u8 isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

void fn_80286688(UnkPlayer* player) {
    u8 mode0B = isMode0B(lbl_8053AAF8);

    if (mode0B || lbl_8053AAF8->unk_0x7E != 0 || !isPlayerBitSet(player->unk_0x4)) {
        return;
    }
    if (fn_8023DE58(fn_8024064C(player)) < 8) {
        player->unk_0x13B8 = 0;
    } else {
        JUTGamePad* pad = fn_8008E328(fn_8030AAF4(player->unk_0x11EC));

        if (!fn_80247534(player) && pad != NULL && (pad->mTrigger & 0x10)) {
            if (player->unk_0x13B8 == 1) {
                player->unk_0x13B8 = 0;
            } else {
                player->unk_0x13B8 = 1;
            }
        }
    }
}
