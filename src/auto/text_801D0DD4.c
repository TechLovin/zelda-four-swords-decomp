// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];

    u8 getUnk131DF(s32 layer) const { return unk_0x131DF[layer]; }
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x218];
    /* 0x230 */ u32 unk_0x230; /* flags */
};

extern "C" {
extern const f32 lbl_8053EFC4; // 0.0f

UnkScene* fn_802D6A9C(void);
bool fn_801D0DD4(UnkActor* self);
}

bool fn_801D0DD4(UnkActor* self) {
    if (fn_802D6A9C()->getUnk131DF(self->mLayer)) {
        return (self->unk_0x230 & 0x18) != 0;
    }
    return self->unk_0x14 <= lbl_8053EFC4;
}
