// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkActor_80176538 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x3C - 0x8];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ s16 unk_0x094;
    /* 0x098 */ s32 unk_0x098; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x190 - 0x10C];
    /* 0x190 */ s32 unk_0x190;
    /* 0x194 */ u8 unk_0x194[0x230 - 0x194];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ u8 unk_0x234[0x238 - 0x234];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s16 unk_0x268;
    /* 0x26C */ Vec3f unk_0x26C;
    /* 0x278 */ Vec3f unk_0x278;
} UnkActor_80176538;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053DB54; /* 1.0f */
extern const f32 lbl_8053DB58;
extern const f32 lbl_8053DB90; /* 4.0f */
extern const f32 lbl_8053DB98;
extern const f32 lbl_8053DB9C;
extern const f32 lbl_8053DBA0;
extern const f32 lbl_8053DBA4;
extern const f32 lbl_8053DBA8;
extern const f32 lbl_8053DBAC;

UnkScene* fn_802D6A9C(void);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F7818(void* manager, s32 type, s32 layer, UnkActor_80176538** actors, s32 excludeId);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DB54;
}

void fn_80176538(UnkActor_80176538* self) {
    s32 layer;

    self->unk_0x060 = lbl_8053DB98;
    self->unk_0x064 = lbl_8053DB98;
    self->unk_0x068 = lbl_8053DB9C;
    self->unk_0x06C = lbl_8053DB9C;
    self->unk_0x070 = lbl_8053DBA0;
    self->unk_0x074 = lbl_8053DBA0;
    self->unk_0x078 = lbl_8053DB90;
    self->unk_0x07C = lbl_8053DB90;
    self->unk_0x080 = lbl_8053DB98;
    self->unk_0x084 = lbl_8053DB58;
    self->unk_0x088 = lbl_8053DB9C;
    self->unk_0x08C = lbl_8053DB9C;
    self->unk_0x264 = (self->mParams >> 4) & 1;
    if (self->unk_0x264 != 0) {
        self->unk_0x060 = lbl_8053DBA4;
        self->unk_0x064 = lbl_8053DBA4;
        self->unk_0x068 = lbl_8053DBA8;
        self->unk_0x06C = lbl_8053DBA8;
    }
    self->mParams &= 0xF;
    self->unk_0x094 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x268 = 0;
    self->unk_0x258 = 0;
    self->unk_0x278.x = lbl_8053DB54;
    self->unk_0x278.y = lbl_8053DB54;
    self->unk_0x278.z = lbl_8053DB54;
    self->unk_0x0B0 = 0x42205;
    self->unk_0x098 = lbl_8053DBAC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    layer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
        self->unk_0x098 &= 1;
    }
    self->unk_0x250 = self->unk_0x098;
    self->unk_0x26C.x = lbl_8053DB58;
    self->unk_0x26C.y = lbl_8053DB58;
    self->unk_0x26C.z = lbl_8053DB58;
    self->mVelocity.x = lbl_8053DB58;
    self->mVelocity.y = lbl_8053DB58;
    self->mVelocity.z = lbl_8053DB58;
    self->unk_0x260 = self->unk_0x108;
    self->unk_0x25C = self->unk_0x260;
    switch (self->mParams) {
    case 3:
        self->unk_0x240 = 30;
        self->unk_0x0B0 = 0;
        self->mParams = 0;
        break;
    case 5: {
        UnkActor_80176538* actors[1024];
        s32 count;
        s32 i;

        self->unk_0x260 = 4;
        self->unk_0x25C = 4;
        self->unk_0x190 = 0;
        self->unk_0x108 = 1000;
        count = fn_801F7818(fn_801F856C(), 'WIZR', self->mLayer, actors, -1);
        for (i = 0; i < count; i++) {
            if (actors[i] != NULL) {
                UnkActor_80176538* actor = actors[i];

                if (actor != NULL && actor->mParams == 1) {
                    self->unk_0x230 = 0;
                    return;
                }
            }
        }
        self->unk_0x230 = 7;
        break;
    }
    case 4:
        self->unk_0x0B0 = 0;
        break;
    }
    self->unk_0x230 = 0;
}
