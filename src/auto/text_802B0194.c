// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// JGeometry::TBox2<f32>
typedef struct TBox2 {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} TBox2; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ TBox2 unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s32 mDirection;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
} UnkActor;

extern const f32 lbl_80540978; // 192.0f
extern const f32 lbl_8054097C; // -32.0f
extern const f32 lbl_80540980; // -256.0f
extern const f32 lbl_80540984; // 32.0f
extern const f32 lbl_80540988; // 256.0f

UnkScene* fn_802D6A9C(void);

static inline TBox2* UnkScene_getLayerBox(UnkScene* self, s32 layer) {
    return layer < 8 ? &self->unk_0xCC : &self->unk_0xDC;
}

static inline void TBox2_set(TBox2* self, f32 x0, f32 y0, f32 x1, f32 y1) {
    self->x0 = x0;
    self->y0 = y0;
    self->x1 = x1;
    self->y1 = y1;
}

void fn_802B0194(UnkActor* self) {
    s32 layer;
    TBox2* box;

    self->mDirection = self->mParams & 0xF;
    self->unk_0x244 = (self->mParams >> 7) & 0x1F;
    self->unk_0x248 = (self->mParams >> 4) & 1;
    self->unk_0x230 = 0;
    self->unk_0x250 = 0;
    self->unk_0x24C = 8;
    self->unk_0x254 = 40;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;

    layer = self->mLayer;
    box = UnkScene_getLayerBox(fn_802D6A9C(), layer);
    self->unk_0x23C = self->mPosZ;

    switch (self->mDirection) {
    case 0:
        self->unk_0x234 = self->mPosX;
        self->unk_0x238 = lbl_80540978 + box->y0;
        TBox2_set(&self->unk_0x060, lbl_8054097C, lbl_80540980, lbl_80540984, lbl_80540988);
        break;
    case 1:
        self->unk_0x234 = self->mPosX;
        self->unk_0x238 = lbl_80540978 + box->y0;
        TBox2_set(&self->unk_0x060, lbl_8054097C, lbl_80540980, lbl_80540984, lbl_80540988);
        break;
    case 2:
        self->unk_0x234 = lbl_80540988 + box->x0;
        self->unk_0x238 = self->mPosY;
        TBox2_set(&self->unk_0x060, lbl_80540980, lbl_8054097C, lbl_80540988, lbl_80540984);
        break;
    case 3:
    default:
        self->unk_0x234 = lbl_80540988 + box->x0;
        self->unk_0x238 = self->mPosY;
        TBox2_set(&self->unk_0x060, lbl_80540980, lbl_8054097C, lbl_80540988, lbl_80540984);
        break;
    }
}
