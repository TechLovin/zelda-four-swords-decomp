// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0xD8];
    /* 0x0D8 */ s32 unk_0xD8[4]; // per player
    /* 0x0E8 */ s32 unk_0xE8[4]; // per player
    /* 0x0F8 */ u8 pad_0x0F8[0x108 - 0xF8];
    /* 0x108 */ s32 unk_0x108[4]; // per player
} UnkStruct_80529DEC;

typedef struct UnkStruct_8041E58C {
    /* 0x000 */ u8 pad_0x000[0x198];
    /* 0x198 */ s32 unk_0x198[4]; // per player
    /* 0x1A8 */ s32 unk_0x1A8[4]; // per player
    /* 0x1B8 */ s32 unk_0x1B8[4]; // per player
    /* 0x1C8 */ u8 pad_0x1C8[0x224 - 0x1C8];
    /* 0x224 */ s16 unk_0x224[4]; // per player
    /* 0x22C */ s16 unk_0x22C[4]; // per player
    /* 0x234 */ u8 pad_0x234[0x289 - 0x234];
    /* 0x289 */ u8 unk_0x289; // one bit per player
    /* 0x28A */ u8 unk_0x28A; // one bit per player
    /* 0x28B */ u8 unk_0x28B; // one bit per player
} UnkStruct_8041E58C;

extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_8022F3DC(s32 player); // leader of a player, -1 if none
u8 fn_8022F514(s32 player);
void fn_80230FD0(s32 player, s32 arg1);
s32 fn_80236100(s32 player);
void fn_8023619C(s32 player, s32 amount);
s32 fn_80236228(s32 player);
void fn_802362C4(s32 player, s32 amount);

static inline int abs(int n) {
    return __abs(n);
}

void fn_8041E708(UnkStruct_8041E58C* self, s32 player, s32 amount, u8 arg3) {
    s32 leader;
    s32 total;

    if (fn_8022F514(player)) {
        leader = fn_8022F3DC(player);
    } else {
        leader = player;
    }

    if (arg3) {
        total = amount + fn_80236100(leader);
        if (total > 9999) {
            amount = 9999 - fn_80236228(leader);
        } else if (total < -5000) {
            amount = -5000 - fn_80236228(leader);
        }
    } else {
        total = amount + fn_80236228(leader);
        if (total > 9999) {
            amount = 9999 - fn_80236228(leader);
        } else if (total < 0) {
            if (fn_80236228(leader) <= 0) {
                amount = 0;
            } else {
                amount = -fn_80236228(leader);
            }
        }
    }

    if (amount >= 1000 || amount <= -1000) {
        self->unk_0x224[player] = __abs(amount) / 100;
        self->unk_0x22C[player] = 0;
    } else {
        fn_80230FD0(player, 0x20034);
    }

    if (arg3) {
        fn_8023619C(leader, amount);
    } else {
        fn_802362C4(leader, amount);
    }

    lbl_80529DEC.unk_0xE8[leader] = fn_80236100(leader);
    self->unk_0x1A8[leader] = 0;
    self->unk_0x28B |= (u8)(1 << leader);
}
