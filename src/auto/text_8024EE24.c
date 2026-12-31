// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3B4 - 0x8];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0xD60 - 0x3B8];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 unk_0xD64[0x11DC - 0xD64];
    /* 0x11DC */ s32 unk_0x11DC; /* countdown */
    /* 0x11E0 */ u8 unk_0x11E0;
    /* 0x11E1 */ u8 unk_0x11E1[0x11EC - 0x11E1];
    /* 0x11EC */ s32 unk_0x11EC; /* controller index */
} UnkPlayer;

extern u8 lbl_8053ACD8[4]; /* per player */
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

s32 fn_8022EA0C(s32 index);
s32 fn_8023DE58(s32 player); /* the player's layer */
s32 fn_8023E10C(s32 player);
const Vec3f* fn_8023E214(s32 player);
u8 fn_8030A308(void* arg0, s32 arg1);
s32 fn_8030AAF4(s32 arg0);
u8 fn_8030381C(s32 index);
void fn_803037D4(s32 index, s32 arg1);
void fn_80402FBC(s32 player, const Vec3f* pos);
void fn_80458880(void* self, u32 arg1, s8 arg2);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

/* same body as fn_8024EFF8 */
static inline void UnkPlayer_playSound(UnkPlayer* player, u32 arg1) {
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

static inline void sendPlayerPos(s32 index) {
    Vec3f pos;

    Vec3f_copy(&pos, fn_8023E214(fn_8022EA0C(index)));
    fn_80402FBC(index, &pos);
}

void fn_8024EE24(UnkPlayer* player) {
    if (player->unk_0xD60 >= 0) {
        return;
    }
    if (player->unk_0x11DC > 0) {
        player->unk_0x11DC--;
        if (player->unk_0x11DC < 0x60) {
            if (!player->unk_0x11E0 && !(player->unk_0x11DC & 0x10)) {
                lbl_8053ACD8[player->mIndex] = 1;
            } else {
                lbl_8053ACD8[player->mIndex] = 0;
            }
            if ((player->unk_0x11DC & 0x1F) == 0xF) {
                UnkPlayer_playSound(player, 9);
            }
        }
        if (fn_8023E10C(fn_8022EA0C(player->mIndex)) < 8) {
            sendPlayerPos(player->mIndex);
        }
    } else if (fn_8023DE58(fn_8022EA0C(player->mIndex)) < 8) {
        lbl_8053ACD8[player->mIndex] = 1;
    } else {
        lbl_8053ACD8[player->mIndex] = 0;
    }
}
