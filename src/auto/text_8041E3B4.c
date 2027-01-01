// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x32];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AEC8 {
    /* 0x00 */ u8 unk_0x00[0x5E];
    /* 0x5E */ u8 unk_0x5E;
} UnkStruct_8053AEC8;

typedef struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x00[0xDC];
    /* 0xDC */ u8 unk_0xDC;
    /* 0xDD */ u8 unk_0xDD; /* one bit per player */
} UnkClass_8053AED0;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131EF];
    /* 0x131EF */ u8 unk_0x131EF;
} UnkScene;

typedef struct UnkStruct_8041E3B4 {
    /* 0x000 */ u8 unk_0x000[0x28F];
    /* 0x28F */ u8 unk_0x28F; /* one bit per player */
    /* 0x290 */ u8 unk_0x290; /* one bit per player */
    /* 0x291 */ u8 unk_0x291[2];
    /* 0x293 */ u8 unk_0x293; /* one bit per player */
} UnkStruct_8041E3B4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AEC8* lbl_8053AEC8;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

s32 fn_80138A30(UnkStruct_8053AAF8* self); /* number of players */
u8 fn_8022AF5C(void);
u8 fn_8022B160(void);
u8 fn_8022B1AC(void);
UnkScene* fn_802D6A9C(void);

#pragma cplusplus on
static inline bool isPlayerBitSet(u8 flags, s32 index) {
    return (flags & (u8)(1 << index)) != 0;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8041E3B4(UnkStruct_8041E3B4* self, s32 index) {
    bool active = isPlayerBitSet(lbl_8053AAF8->unk_0x82, index);
    if (!active) {
        self->unk_0x28F &= ~(u8)(1 << index);
        return;
    }
    bool requested = isPlayerBitSet(lbl_8053AED0->unk_0xDD, index);
    if (requested && !(self->unk_0x290 & (u8)(1 << index))) {
        self->unk_0x290 |= (u8)(1 << index);
        self->unk_0x28F |= (u8)(1 << index);
        return;
    }
    if (lbl_8053AED0->unk_0xDC & 0x10) {
        self->unk_0x28F &= ~(u8)(1 << index);
        return;
    }
    if (fn_802D6A9C()->unk_0x131EF != 0 || fn_8022AF5C() || fn_8022B1AC() || fn_8022B160()) {
        self->unk_0x28F &= ~(u8)(1 << index);
        self->unk_0x293 |= (u8)(1 << index);
        return;
    }
    if (lbl_8053AEC8->unk_0x5E == 1) {
        for (s32 i = 0; i < fn_80138A30(lbl_8053AAF8); i++) {
            self->unk_0x28F |= (u8)(1 << i);
        }
        lbl_8053AEC8->unk_0x5E = 0;
        return;
    }
    if (lbl_8053AAF8->unk_0x4C == 0xB) {
        self->unk_0x28F &= ~(u8)(1 << index);
        return;
    }
    if (!fn_8022B1AC() && !fn_8022B160() && (self->unk_0x293 & (u8)(1 << index))) {
        self->unk_0x28F |= (u8)(1 << index);
        self->unk_0x293 &= ~(u8)(1 << index);
    }
}
#pragma cplusplus reset
