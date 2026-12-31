// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 unk_0x4; /* bit index into UnkStruct_8053AAF8.unk_0x82 */
    /* 0x0008 */ u8 unk_0x0008[0x458 - 0x8];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x0459[0xCFE - 0x459];
    /* 0x0CFE */ u8 unk_0xCFE;
    /* 0x0CFF */ u8 unk_0x0CFF[0xD60 - 0xCFF];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
    /* 0x0D64 */ u8 unk_0x0D64[0xD70 - 0xD64];
    /* 0x0D70 */ s32 unk_0xD70; /* 0-3 when valid */
    /* 0x0D74 */ u8 unk_0x0D74[0x11EC - 0xD74];
    /* 0x11EC */ s32 unk_0x11EC; /* player index */
    /* 0x11F0 */ u8 unk_0x11F0[0x1248 - 0x11F0];
    /* 0x1248 */ s32 unk_0x1248;
} UnkPlayer;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022F340(s32 index);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

/* text_80189DEC.c has the same test as an out-of-line function. */
static inline BOOL isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) != 0;
}

void fn_80262188(UnkPlayer* player) {
    player->unk_0x458 = 0;
    if (player->unk_0x1248 != 0x33 && player->unk_0xCFE == 0) {
        fn_8024F0E8(player, 0x10007);
    }
    if (player->unk_0xD70 >= 0 && lbl_8053AAF8->unk_0x7E != 0 && !isPlayerBitSet(player->unk_0x4) &&
        player->unk_0xD60 < 0) {
        player->unk_0x11EC = fn_8022F340(player->unk_0xD70);
        player->unk_0xD60 = fn_8022F340(player->unk_0xD70);
    }
}
