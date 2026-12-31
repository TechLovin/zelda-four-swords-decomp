// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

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
    /* 0x1C8 */ u8 pad_0x1C8[0x289 - 0x1C8];
    /* 0x289 */ u8 unk_0x289; // one bit per player
    /* 0x28A */ u8 unk_0x28A; // one bit per player
    /* 0x28B */ u8 unk_0x28B; // one bit per player
} UnkStruct_8041E58C;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_8022F3DC(s32 player); // leader of a player, -1 if none
u8 fn_8022F514(s32 player);
s32 fn_80236100(s32 player);
s32 fn_802375B0(s32 player);
s32 fn_80237774(s32 player);

static inline BOOL isPlayerBitSet(s32 index) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << index)) ? TRUE : FALSE;
}

void fn_8041E58C(UnkStruct_8041E58C* self) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (isPlayerBitSet(i)) {
            lbl_80529DEC.unk_0xD8[i] = fn_80237774(i);
            for (j = 0; j < 4; j++) {
                if (j != i && fn_8022F514(j) && i == fn_8022F3DC(j)) {
                    lbl_80529DEC.unk_0xD8[j] = lbl_80529DEC.unk_0xD8[i];
                }
            }
            self->unk_0x28A |= (u8)(1 << i);
            self->unk_0x198[i] = 0;
            lbl_80529DEC.unk_0xE8[i] = fn_80236100(i);
            self->unk_0x28B |= (u8)(1 << i);
            self->unk_0x1A8[i] = 0;
            lbl_80529DEC.unk_0x108[i] = fn_802375B0(i);
            for (j = 0; j < 4; j++) {
                if (j != i && fn_8022F514(j) && i == fn_8022F3DC(j)) {
                    lbl_80529DEC.unk_0x108[j] = lbl_80529DEC.unk_0x108[i];
                }
            }
            self->unk_0x289 |= (u8)(1 << i);
            self->unk_0x1B8[i] = 0;
        }
    }
}
