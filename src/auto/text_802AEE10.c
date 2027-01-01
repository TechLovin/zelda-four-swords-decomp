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
extern const s32 lbl_8046C8B0[7]; /* width in tiles, by type */
extern const s32 lbl_8046C8CC[7]; /* height in tiles, by type */
extern const f32 lbl_805408C8; /* 0.0f */
extern const f32 lbl_805408DC; /* 32.0f */
extern const f32 lbl_805408F4; /* 40.0f */
extern const f32 lbl_805408FC; /* -16.0f */
extern const f32 lbl_80540900; /* -50.0f */
extern const f32 lbl_80540904; /* 24.0f */
extern const f32 lbl_80540908; /* 50.0f */
extern const f32 lbl_8054090C; /* 16.0f */
extern const f32 lbl_80540948; /* -20.0f */
extern const f32 lbl_8054094C; /* 20.0f */
extern const f32 lbl_80540950; /* -32.0f */
extern const f32 lbl_80540954; /* -40.0f */
extern const f32 lbl_80540958; /* -24.0f */
extern const f32 lbl_8054095C; /* -0.06f */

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

static inline void setTile(s32 layer, s32 index, s32 tile) {
    fn_802F9974(lbl_8053AB10->unk_0x20, layer, index, tile);
}

void fn_802AEE10(Actor* self) {
    self->mType = self->mParams & 0x7F;
    self->unk_0x238 = (self->mParams >> 7) & 0x1F;
    self->unk_0x240 = (self->mParams >> 12) & 0xFFF;
    self->unk_0x23C = (self->mParams >> 24) & 3;
    self->unk_0x248 = lbl_805408C8;

    switch (self->mType) {
        case 0:
        case 1:
        case 6:
        default:
            if (self->unk_0x23C == 1) {
                UnkBox_set(&self->mBox, lbl_80540948, lbl_80540948, lbl_8054094C, lbl_8054094C);
            } else {
                UnkBox_set(&self->mBox, lbl_80540950, lbl_80540950, lbl_805408DC, lbl_805408DC);
            }
            break;
        case 2:
            UnkBox_set(&self->mBox, lbl_80540954, lbl_80540950, lbl_805408F4, lbl_805408DC);
            break;
        case 3:
            UnkBox_set(&self->mBox, lbl_80540958, lbl_80540950, lbl_80540904, lbl_805408DC);
            break;
        case 4:
        case 5:
            UnkBox_set(&self->mBox, lbl_805408FC, lbl_80540900, lbl_80540904, lbl_80540908);
            self->unk_0x248 = lbl_8054095C;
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

        for (i = 0; i < lbl_8046C8B0[self->mType]; i++) {
            y = self->mPos.y;
            for (j = 0; j < lbl_8046C8CC[self->mType]; j++) {
                s32 tileX = x - left;
                s32 tileY = y - top;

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
                setTile(self->mLayer,
                        ((tileY & 0x100) << 1) | (tileX & 0x100) | (tileY & 0xF0) | ((tileX & 0xF0) >> 4), 6);
                y += lbl_8054090C;
            }
            x += lbl_8054090C;
        }
    }

    self->unk_0x230 = 0;
}
