// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ Vec2f min;
    /* 0x8 */ Vec2f max;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0xCC];
    /* 0x000CC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0x000DC */ UnkBox unk_0xDC; /* the other layers */
    /* 0x000EC */ u8 unk_0xEC[0x131DF - 0xEC];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; /* by layer */
} UnkScene;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x11C - 0x9C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ void* mEmitters[4];
    /* 0x240 */ s32 mState;
    /* 0x244 */ u8 unk_0x244[0x250 - 0x244];
    /* 0x250 */ s32 mType;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; // -1: none
    /* 0x25C */ UnkBox mLayerBox;
    /* 0x26C */ s32 mTileIndex;
    /* 0x270 */ s32 mTileX; // in pixels, from the layer's corner
    /* 0x274 */ s32 mTileY;
    /* 0x278 */ u8 unk_0x278;
    /* 0x279 */ u8 unk_0x279[0x27C - 0x279];
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x290 - 0x284];
    /* 0x290 */ u8 unk_0x290;
    /* 0x291 */ u8 unk_0x291[0x294 - 0x291];
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ u8 unk_0x298[0x29C - 0x298];
    /* 0x29C */ u16 mTile;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540BB8; /* 1.0f */
extern const f32 lbl_80540BC4; /* 1000.88f */
extern const f32 lbl_80540BC8; /* 8.0f */
extern const f32 lbl_80540BD0; /* -6.0f */
extern const f32 lbl_80540BD4; /* 6.0f */
extern const f32 lbl_80540BD8; /* -8.0f */
extern const f32 lbl_80540BDC; /* 1.5f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
BOOL fn_801EE3C0(u16 id);
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);
BOOL fn_802D7384(UnkScene* self, s32 index);
void fn_802D73CC(UnkScene* self, s32 index, u8 set);

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->min.x = left;
    self->min.y = top;
    self->max.x = right;
    self->max.y = bottom;
}

static inline UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline s32 getTileIndex(s32 x, s32 y) {
    return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF);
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80540BB8;
}

void fn_802BD25C(UnkActor* self) {
    self->mType = (self->mParams >> 6) & 0xF;
    self->mDirection = (self->mParams >> 4) & 3;
    self->unk_0x258 = self->mParams & 0xF;
    if (self->unk_0x258 == 0xF) {
        self->unk_0x258 = -1;
    }
    self->unk_0x290 = 0;
    self->unk_0x294 = 0;
    self->unk_0x27C = 0;
    self->mEmitters[0] = NULL;
    self->mEmitters[1] = NULL;
    self->mEmitters[2] = NULL;
    self->mEmitters[3] = NULL;

    self->mLayerBox = *getLayerBox(self->mLayer);
    self->mTileX = self->mPos.x - self->mLayerBox.min.x;
    self->mTileY = self->mPos.y - self->mLayerBox.min.y;
    if (self->mTileX < 0) {
        self->mTileX = 0;
    } else if (self->mTileX >= 0x200) {
        self->mTileX = 0x1FF;
    }
    if (self->mTileY < 0) {
        self->mTileY = 0;
    } else if (self->mTileY >= 0x200) {
        self->mTileY = 0x1FF;
    }
    self->mTileIndex = ((self->mTileY & 0x100) << 1) | (self->mTileX & 0x100) | (self->mTileY & 0xF0) |
                       ((self->mTileX >> 4) & 0xF);

    if (self->mType != 0 || (self->mType == 0 && !(u8)fn_802D7384(fn_802D6A9C(), self->mTileIndex))) {
        UnkBox_set(&self->unk_0x060, lbl_80540BD0, lbl_80540BD0, lbl_80540BD4, lbl_80540BD4);
        UnkBox_set(&self->unk_0x080, lbl_80540BD8, lbl_80540BD8, lbl_80540BC8, lbl_80540BC8);
        self->mTile = fn_80226850(&self->mPos, self->mLayer);
        if (self->mLayer < 8) {
            u32 time;
            s32 layer;

            self->mState = 0;
            if (self->mType == 3) {
                self->mEmitters[0] = fn_8013CC50(self->mLayer, &self->mPos, 0x19F, 0, 0, NULL, NULL, 1, lbl_80540BB8);
                self->mEmitters[1] = fn_8013CC50(self->mLayer, &self->mPos, 0x1A0, 0, 0, NULL, NULL, 1, lbl_80540BB8);
                self->mEmitters[2] = fn_8013CC50(self->mLayer, &self->mPos, 0x1A1, 0, 0, NULL, NULL, 1, lbl_80540BB8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x54D, 1, 0, NULL, NULL, 1, lbl_80540BDC);
            } else if (self->mType != 6) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x349, 0, 0, NULL, NULL, 1, lbl_80540BB8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x34A, 0, 0, NULL, NULL, 1, lbl_80540BB8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x34B, 0, 0, NULL, NULL, 1, lbl_80540BB8);
                fn_8013CC50(self->mLayer, &self->mPos, 0x54D, 1, 0, NULL, NULL, 1, lbl_80540BB8);
                self->unk_0x290 = 1;
                self->unk_0x294 = 10;
            }

            time = (self->mParams >> 12) & 0xF;
            if (time == 0) {
                self->unk_0x254 = 30;
            } else {
                self->unk_0x254 = time * 2;
                if (self->unk_0x254 < 21) {
                    self->unk_0x27C = (s32)(lbl_80540BC4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) & 7;
                }
            }
            self->unk_0x278 = 0;

            layer = self->mLayer;
            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) == 0 && (u8)fn_801EE3C0(self->mTile) == TRUE) {
                fn_802D73CC(fn_802D6A9C(), self->mTileIndex, 1);
            }
        } else {
            self->mState = 3;
            self->unk_0x280 = 0;
        }
    } else {
        self->unk_0x11C = 0;
    }
}
