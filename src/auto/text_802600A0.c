// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0xD60 - 0x3B8];
    /* 0x0D60 */ s32 unk_0xD60;
    /* 0x0D64 */ u8 unk_0xD64[0xD70 - 0xD64];
    /* 0x0D70 */ s32 unk_0xD70;
    /* 0x0D74 */ u8 unk_0xD74[0x11EC - 0xD74];
    /* 0x11EC */ s32 unk_0x11EC;
} UnkPlayer;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, Vec3f* pos, s32 params, s32 arg5, s32 arg6);
u8 fn_8022E438(s32 index, s32 otherIndex);
s32 fn_8022F340(s32 index);
void fn_80230C6C(s32 index);
void fn_80233F78(s32 index);
s32 fn_8023DE58(s32 index); /* the player's layer */
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80243194(UnkPlayer* player, s32 otherIndex);
s32 fn_802486A0(UnkPlayer* player);
void fn_80248FF0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 arg1);
u8 fn_80270A8C(UnkPlayer* player);

BOOL fn_802600A0(UnkPlayer* player, s32 otherIndex) {
    if (fn_80270A8C(player)) {
        return FALSE;
    }

    if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << player->mIndex)) && !fn_8022E438(player->mIndex, otherIndex) &&
        (lbl_8053AAF8->unk_0x7E == 0 || fn_802486A0(player) != 4) &&
        (fn_8023DE58(otherIndex) != 8 || player->mLayer >= 8)) {
        player->unk_0xD60 = fn_8022F340(otherIndex);
        player->unk_0x11EC = fn_8022F340(otherIndex);
        fn_801F9484(fn_801F856C(), 'TSNO', player->mLayer, &player->mPos, (otherIndex & 3) | (player->mIndex << 2), -1,
                    otherIndex);
        if (otherIndex > player->mIndex) {
            fn_80233F78(fn_80240644(player));
        }
    } else if (fn_80251AEC(player, 0x19)) {
        player->unk_0xD70 = otherIndex;
        if (fn_802486A0(player) != 4) {
            s32 i;
            for (i = 0; i < 4; i++) {
                if (fn_80243194(player, i) && i != player->mIndex) {
                    fn_80230C6C(i);
                }
            }
        }
    } else {
        return FALSE;
    }

    fn_80248FF0(player);
    return TRUE;
}
