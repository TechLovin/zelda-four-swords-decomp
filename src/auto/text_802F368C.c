// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC; /* the other layers */
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox mBox;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x252 - 0x24C];
    /* 0x252 */ s16 unk_0x252;
} Actor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const s32 lbl_8046F788[7]; /* width in tiles, by type */
extern const s32 lbl_8046F7A4[7]; /* height in tiles, by type */

UnkScene* fn_802D6A9C(void);
void fn_802F9974(void* self, s32 layer, s32 index, u16 tile);

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline s32 packTileIndex(s32 x, s32 y) {
    return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF);
}

static inline void setTile(s32 layer, s32 index, s32 tile) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

extern const f32 lbl_80541440; /* 0.0f */
extern const f32 lbl_80541454; /* 32.0f */
extern const f32 lbl_8054146C; /* 40.0f */
extern const f32 lbl_80541474; /* -16.0f */
extern const f32 lbl_80541478; /* -50.0f */
extern const f32 lbl_8054147C; /* 24.0f */
extern const f32 lbl_80541480; /* 50.0f */
extern const f32 lbl_80541488; /* 16.0f */
extern const f32 lbl_805414C0; /* -32.0f */
extern const f32 lbl_805414C4; /* -40.0f */
extern const f32 lbl_805414C8; /* -24.0f */
extern const f32 lbl_805414CC; /* -0.06f */
void fn_802F368C(Actor* self) {
    self->mType = self->mParams & 0xF;
    self->unk_0x238 = (self->mParams >> 4) & 0xF;
    self->unk_0x240 = (self->mParams >> 12) & 0xFFF;
    self->unk_0x248 = lbl_80541440;

    switch (self->mType) {
        case 0:
        case 1:
        case 6:
        default:
            UnkBox_set(&self->mBox, lbl_805414C0, lbl_805414C0, lbl_80541454, lbl_80541454);
            break;
        case 2:
            UnkBox_set(&self->mBox, lbl_805414C4, lbl_805414C0, lbl_8054146C, lbl_80541454);
            break;
        case 3:
            UnkBox_set(&self->mBox, lbl_805414C8, lbl_805414C0, lbl_8054147C, lbl_80541454);
            break;
        case 4:
        case 5:
            UnkBox_set(&self->mBox, lbl_80541474, lbl_80541478, lbl_8054147C, lbl_80541480);
            self->unk_0x248 = lbl_805414CC;
            break;
    }

    self->unk_0x244 = 20;
    if (lbl_8053AAF8->unk_0x7F == 1) {
        self->unk_0x252 = 12;
    } else {
        self->unk_0x252 = 13;
    }

    if (self->mType >= 2) {
        f32 x = self->mPos.x;
        f32 y;
        UnkBox box = *getLayerBox(self->mLayer);
        f32 left = box.left;
        f32 top = box.top;
        s32 i;
        s32 j;

        for (i = 0; i < lbl_8046F788[self->mType]; i++) {
            y = self->mPos.y;
            for (j = 0; j < lbl_8046F7A4[self->mType]; j++) {
                s32 tileX = x - left;
                s32 tileY = y - top;
                s32 index;

                if (tileX < 0) {
                    tileX = 0;
                } else if (tileX >= 0x200) {
                    tileX = 0x1FF;
                }
                if (tileY < 0) {
                    tileY = 0;
                } else if (tileY >= 0x200) {
                    tileY = 0x1FF;
                }
                index = (tileX & 0x100) | ((tileY & 0x100) << 1);
                index |= (tileY & 0xF0) | ((tileX >> 4) & 0xF);
                setTile(self->mLayer, index, 6);
                y += lbl_80541488;
            }
            x += lbl_80541488;
        }
    }

    self->unk_0x230 = 0;
}
