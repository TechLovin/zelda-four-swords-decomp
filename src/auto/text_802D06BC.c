/* Functions from 0x802D06BC to 0x802D0900, found by decomp-toolkit. */
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3;

// Spawner of enemies and items (fn_802D010C is its update function).
typedef struct UnkActor_802D06BC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3 mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mSpawnTypes[3];
    /* 0x240 */ s32 mSpawnCount;
    /* 0x244 */ s32 mSpawnMax;
    /* 0x248 */ s32 mSpawnTimer;
    /* 0x24C */ s32 mSpawnInterval;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 mSpawnTypeIndex;
    /* 0x258 */ Vec3 mSpawnPos;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ s32 mSpawnedIds[256];
    /* 0x674 */ s32 unk_0x674;
} UnkActor_802D06BC;

extern const f32 lbl_80540E7C;
extern const f32 lbl_80540E8C;
extern const f32 lbl_80540E9C;
extern const f32 lbl_80540EA0;
extern const f32 lbl_80540EA4;

void fn_802D06BC(UnkActor_802D06BC* self) {
    int i;

    for (i = 0; i < 256; i++) {
        self->mSpawnedIds[i] = -1;
    }
    self->unk_0x060 = lbl_80540E9C;
    self->unk_0x064 = lbl_80540E9C;
    self->unk_0x068 = lbl_80540EA0;
    self->unk_0x06C = lbl_80540EA0;
    self->mSpawnTypes[0] = (self->mParams >> 22) & 0x1F;
    self->mSpawnTypes[1] = (self->mParams >> 17) & 0x1F;
    self->mSpawnTypes[2] = (self->mParams >> 12) & 0x1F;
    self->mSpawnInterval = ((self->mParams >> 7) & 0x1F) * 30;
    if (self->mSpawnInterval == 0) {
        self->mSpawnInterval = 10;
    }
    self->mSpawnTimer = 1;
    self->mSpawnMax = self->mParams & 0x7F;
    if (self->mSpawnMax == 0) {
        self->mSpawnMax = 256;
    }
    self->mSpawnCount = 0;
    self->unk_0x250 = self->mParams >> 27;
    self->mState = 0;
    self->unk_0x264 = 3;
    self->unk_0x268 = 0;
    self->unk_0x674 = 0;
    self->unk_0x26C = 1;
    for (i = 0; i < 3; i++) {
        if (self->mSpawnTypes[i] == 10 || self->mSpawnTypes[i] == 17 || self->mSpawnTypes[i] == 19 || self->mSpawnTypes[i] == 11 ||
            self->mSpawnTypes[i] == 12 || self->mSpawnTypes[i] == 13 || self->mSpawnTypes[i] == 15 || self->mSpawnTypes[i] == 14) {
            self->unk_0x26C = 0;
        }
    }
    self->unk_0x270 = lbl_80540E8C;
    self->mSpawnTypeIndex = 0;
    self->mSpawnPos.x = lbl_80540E7C + self->mPos.x;
    self->mSpawnPos.y = lbl_80540EA4 + self->mPos.y;
    self->mSpawnPos.z = self->mPos.z;
}
