// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkActor_802C2300 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x198 - 0x8];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x280 - 0x19C];
    /* 0x280 */ s32 mState;
    /* 0x284 */ u8 unk_0x284[0x2A0 - 0x284];
    /* 0x2A0 */ s32 mLeader; /* leader of mPlayer, or mPlayer itself */
    /* 0x2A4 */ s32 mPlayer;
} UnkActor_802C2300;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022CAF8(s32 player);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F478(s32 player);
u8 fn_8022F514(s32 player);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_8023077C(void);
u8 fn_802308E0(s32 player);
u8 fn_802D46D8(void* scene, s32 player, u32 index, u8 set);
void* fn_802D6A9C(void);
u8 fn_802DE7CC(void);

/* player whose bit is set in a hit mask */
static inline u8 getHitPlayer(u8 flags) {
    u8 player = 0;

    if (flags & 2) {
        player = 1;
    } else if (flags & 4) {
        player = 2;
    } else if (flags & 8) {
        player = 3;
    }
    return player;
}

s32 fn_802C2300(UnkActor_802C2300* self, u8 flags) {
    u8 player;

    if (self->mState != 0) {
        return 0;
    }
    if (!fn_802DE7CC()) {
        return 0;
    }

    player = 0;
    if (flags & 2) {
        player = 1;
    } else if (flags & 4) {
        player = 2;
    } else if (flags & 8) {
        player = 3;
    }

    if (fn_8022CAF8(player) == 4) {
        if (fn_8022F478(player)) {
            return 0;
        }
        self->mPlayer = player;
        if (fn_8022F514(player)) {
            player = fn_8022F3DC(player);
        }
        self->mLeader = player;
    } else {
        if (fn_8022F514(player)) {
            player = fn_8022F3DC(player);
        }
        self->mPlayer = player;
        self->mLeader = player;
    }

    if (!fn_802D46D8(fn_802D6A9C(), self->mLeader, 0x168, 0)) {
        if (lbl_8053AAF8->unk_0x7E == 1) {
            if (fn_802308E0(self->mLeader) == 1) {
                fn_8022FE80(self->mPlayer, self->mLayer, self->mId, 0, 0);
            }
        } else if (fn_8023077C() == 1) {
            fn_8022FE80(self->mPlayer, self->mLayer, self->mId, 0, 0);
        }
        return 1;
    }
    return 0;
}
