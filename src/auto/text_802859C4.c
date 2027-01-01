// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mPlayerIdx;
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x3B4 */ s32 unk_0x3B4;
    /* 0x3B8 */ u8 unk_0x3B8[0x434 - 0x3B8];
    /* 0x434 */ u8 unk_0x434;
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */

u32 fn_8022C5EC(s32 index, u32 mask);
f32 fn_8022C6AC(s32 index);
f32 fn_8022CFE8(s32 index);
s32 fn_8023DE58(s32 index);
s32 fn_80240644(UnkPlayer* player); // index of the leader
u8 fn_80240808(UnkPlayer* player);  // has a leader
s32 fn_80240888(UnkPlayer* player); // turn in the group
u32 fn_80246B10(UnkPlayer* player, u32 mask);
f32 fn_80246F28(UnkPlayer* player); // stick magnitude
s32 fn_802486A0(UnkPlayer* player); // mode of the player's group
s32 fn_80248778(UnkPlayer* player); // position in the group
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
void fn_80261480(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
u8 fn_80275D9C(UnkPlayer* player);
void fn_8027E7E0(UnkPlayer* player);
void fn_8027EB04(UnkPlayer* player);

static inline s32 UnkPlayer_getUnk3B4(UnkPlayer* player) {
    return player->unk_0x3B4;
}

void fn_802859C4(UnkPlayer* player) {
    if (lbl_80540360 != player->mPos.z && !player->unk_0x434) {
        player->mPos.z = lbl_80540360;
    }
    if (!fn_80275D9C(player)) {
        if (fn_80240808(player)) {
            if (fn_802486A0(player) == 4 && fn_80240888(player) != fn_80248778(player)) {
                if (lbl_80540360 != fn_80246F28(player)) {
                    fn_80251AEC(player, 2);
                }
            } else if (fn_8022C5EC(fn_80240644(player), 0x40)) {
                fn_80251AEC(player, 3);
            } else if (lbl_80540360 != fn_8022C6AC(player->mPlayerIdx)) {
                fn_80251AEC(player, 3);
            } else if (lbl_80540360 == fn_8022C6AC(fn_80240644(player)) &&
                       fn_8022CFE8(player->mPlayerIdx) > lbl_80540360 &&
                       fn_8023DE58(fn_80240644(player)) == UnkPlayer_getUnk3B4(player)) {
                fn_80251AEC(player, 3);
            }
        } else if (fn_802486A0(player) == 3) {
            if (lbl_80540360 != fn_80246F28(player)) {
                if (fn_80246B10(player, 0x40)) {
                    fn_80251AEC(player, 3);
                } else {
                    fn_80251AEC(player, 2);
                }
            } else if (lbl_80540360 != fn_8022CFE8(player->mPlayerIdx)) {
                fn_80251AEC(player, 3);
            }
        } else if (lbl_80540360 != fn_80246F28(player)) {
            fn_80251AEC(player, 2);
        }
    }
    if (fn_802486A0(player) == 4 && fn_80240888(player) != fn_80248778(player)) {
        fn_8027E7E0(player);
    } else {
        fn_8027EB04(player);
        if (player->unk_0x434) {
            fn_80251AEC(player, 2);
        }
    }
    fn_80261480(player);
    fn_80268B3C(player);
}
