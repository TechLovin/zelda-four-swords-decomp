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
} UnkPlayer;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_80540378; /* 1.5f */

u32 fn_8022C52C(s32 index, u32 mask);
u32 fn_8022C5EC(s32 index, u32 mask);
f32 fn_8022C6AC(s32 index);
f32 fn_8022CFE8(s32 index);
s32 fn_8023DE58(s32 index);
s32 fn_80240644(UnkPlayer* player); // index of the leader
u8 fn_80240808(UnkPlayer* player);  // has a leader
u8 fn_80251AEC(UnkPlayer* player, s32 arg1);
void fn_80261480(UnkPlayer* player);
void fn_80268B3C(UnkPlayer* player);
u8 fn_80275D9C(UnkPlayer* player);
void fn_8027EB04(UnkPlayer* player);
void fn_8027EEB4(UnkPlayer* player);
void fn_8027FA08(UnkPlayer* player, Vec3f* pos);
void fn_802808E8(UnkPlayer* player, f32 arg1);

static inline s32 UnkPlayer_getUnk3B4(UnkPlayer* player) {
    return player->unk_0x3B4;
}

void fn_80285690(UnkPlayer* player) {
    if (!fn_80275D9C(player) && fn_80240808(player)) {
        Vec3f pos;

        fn_8027FA08(player, &pos);
        if (fn_8022C5EC(fn_80240644(player), 0x40)) {
            fn_80251AEC(player, 3);
        } else if (fn_8022C52C(fn_80240644(player), 0x40) && lbl_80540360 != fn_8022C6AC(player->mPlayerIdx)) {
            fn_80251AEC(player, 3);
        } else if (lbl_80540360 == fn_8022C6AC(fn_80240644(player)) && fn_8022CFE8(player->mPlayerIdx) > lbl_80540360) {
            s32 layer = player->unk_0x3B4;

            if (fn_8023DE58(fn_80240644(player)) == layer) {
                fn_80251AEC(player, 3);
            }
        }
    }
    fn_802808E8(player, lbl_80540378);
    fn_8027EB04(player);
    fn_8027EEB4(player);
    fn_80261480(player);
    fn_80268B3C(player);
}
