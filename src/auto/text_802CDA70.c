/* Functions from 0x802CDA70 to 0x802CDB18, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkVec2_802CDA70 {
    f32 x;
    f32 y;
} UnkVec2_802CDA70;

typedef struct UnkActor_802CDA70 {
    u8 unk_0x0[0xC];
    /* 0x00C */ UnkVec2_802CDA70 mPos;
    u8 unk_0x14[0x60 - 0x14];
    /* 0x060 */ UnkVec2_802CDA70 mBoxMin;
    /* 0x068 */ UnkVec2_802CDA70 mBoxMax;
    u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 mType;
    /* 0x23C */ s32 unk_0x23C;
} UnkActor_802CDA70;

extern const f32 lbl_80540E14; // -5.0f
extern const f32 lbl_80540E18;
extern const f32 lbl_80540E1C;

