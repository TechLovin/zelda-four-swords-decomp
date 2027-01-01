// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3B4 - 0x8];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; // direction
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction, 4-7 are the diagonals
    /* 0x03EC */ u8 unk_0x3EC[0x1214 - 0x3EC];
    /* 0x1214 */ u8 unk_0x1214;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern const s32 lbl_8046C0B8[4]; // direction for each player
extern const s32 lbl_8046C0C8[4]; // direction for each player

u8 fn_8022D75C(s32 index);
s32 fn_80230B70(s32 index);
s32 fn_80230CFC(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
u8 fn_80241230(UnkPlayer* player);
u8 fn_802412A4(UnkPlayer* player);
u32 fn_80246B10(UnkPlayer* player, u32 mask);
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80248970(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void setDirection(UnkPlayer* player, s32 direction) {
    player->unk_0x3DC = direction;
    player->unk_0x3E8 = direction;
}

void fn_8027EB04(UnkPlayer* player) {
    if (!fn_80241230(player) && !fn_802412A4(player) && !player->unk_0x1214) {
        if (fn_802486A0(player) != 4 && fn_80240808(player) && fn_8022D75C(fn_80240644(player))) {
            return;
        }
        if (fn_802486A0(player) == 3 && fn_80248970(player) >= 2) {
            s32 layer = player->mLayer;
            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
                setDirection(player, lbl_8046C0B8[player->mIndex]);
            } else {
                setDirection(player, lbl_8046C0C8[player->mIndex]);
            }
            return;
        }
        if (fn_80240808(player) && fn_802486A0(player) != 5 && fn_802486A0(player) != 4) {
            player->unk_0x3DC = fn_80230CFC(fn_80240644(player));
            player->unk_0x3E8 = fn_80230B70(fn_80240644(player));
            return;
        }
    }

    if (fn_80246B10(player, 2)) {
        if (fn_80246B10(player, 8)) {
            if (player->unk_0x3DC != 0 && player->unk_0x3DC != 3) {
                player->unk_0x3DC = 0;
            }
            player->unk_0x3E8 = 6;
        } else if (fn_80246B10(player, 4)) {
            if (player->unk_0x3DC != 0 && player->unk_0x3DC != 2) {
                player->unk_0x3DC = 0;
            }
            player->unk_0x3E8 = 4;
        } else {
            setDirection(player, 0);
        }
    } else if (fn_80246B10(player, 1)) {
        if (fn_80246B10(player, 8)) {
            if (player->unk_0x3DC != 1 && player->unk_0x3DC != 3) {
                player->unk_0x3DC = 1;
            }
            player->unk_0x3E8 = 7;
        } else if (fn_80246B10(player, 4)) {
            if (player->unk_0x3DC != 1 && player->unk_0x3DC != 2) {
                player->unk_0x3DC = 1;
            }
            player->unk_0x3E8 = 5;
        } else {
            setDirection(player, 1);
        }
    } else if (fn_80246B10(player, 8)) {
        setDirection(player, 3);
    } else if (fn_80246B10(player, 4)) {
        setDirection(player, 2);
    }
}
