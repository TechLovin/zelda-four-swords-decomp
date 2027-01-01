// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

#define SPRITE_X_HIDDEN 0x180
#define SPRITE_Y_HIDDEN 0xE0

typedef f32 Mtx[3][4];

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

/* a GBA sprite: tile and x position are split over two bytes */
struct UnkSprite {
    /* 0x0 */ u8 mTileLow;
    /* 0x1 */ u8 mY;
    /* 0x2 */ u8 mXLow;
    /* 0x3 */ u8 mKind : 3;
    u8 unk_0x3_4 : 1;
    u8 unk_0x3_3 : 1;
    u8 mTileHigh : 2;
    u8 mXHigh : 1;
}; // size 0x4

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

union UnkColor {
    /* 0x0 */ s32 value;
    struct {
        /* 0x0 */ u8 r;
        /* 0x1 */ u8 g;
        /* 0x2 */ u8 b;
        /* 0x3 */ u8 a;
    } rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
    /* 0x1E */ u8 unk_0x1E;
    /* 0x1F */ u8 unk_0x1F;
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
    /* 0x22 */ u8 unk_0x22;
    /* 0x23 */ u8 unk_0x23;
    /* 0x24 */ u8 unk_0x24;
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u8 unk_0x26;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ u8 unk_0x2C;
    /* 0x2D */ u8 unk_0x2D;
    /* 0x2E */ u8 unk_0x2E;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ s32 unk_0x38;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80471208[]; /* "player_sob.bin" */
extern u8 lbl_80506DB8[4][4];
extern u8 lbl_80506DC8[4][4];
extern u8 lbl_8053ACFC[4];

void fn_80046D7C(Mtx m, f32 x, f32 y, f32 z); /* PSMTXScale */
s32 fn_80237060(s32 index);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80302C34(const UnkSprite* sprite, s32 screen, s32 player, u8 playerMask, u8 arg4);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline s32 signExtend(s32 value, s32 bits) {
    s32 highBits = -1;

    highBits <<= bits;
    return value | highBits;
}

static inline void UnkPaletteMap_fill(UnkPaletteMap* self, u8 palette) {
    s32 i;

    for (i = 0; i < 16; i++) {
        self->mEntries[i] = palette;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
    self->mMtx = 0;
    self->unk_0x1C = 0;
    self->unk_0x1D = 0;
    self->unk_0x1E = 0;
    self->unk_0x1F = 1;
    self->unk_0x20 = 1;
    self->unk_0x21 = 0;
    self->unk_0x22 = 0;
    self->unk_0x23 = 0;
    self->unk_0x24 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 1;
    self->unk_0x28 = 3;
    self->unk_0x2C = 1;
    self->unk_0x2D = 0;
    self->unk_0x2E = 0;
    self->unk_0x30 = -1;
    self->unk_0x34 = 0;
    self->unk_0x38 = 2;
}

void fn_80302C34(const UnkSprite* sprite, s32 screen, s32 player, u8 playerMask, u8 arg4) {
    UnkDrawParams params;
    Mtx mtx;
    Vec3f pos;
    s32 x;
    s32 y;
    s32 tile;

    UnkDrawParams_init(&params);
    x = (sprite->mXHigh << 8) | sprite->mXLow;
    y = sprite->mY;
    if (x == SPRITE_X_HIDDEN) {
        return;
    }
    if (y == SPRITE_Y_HIDDEN) {
        return;
    }
    if (lbl_8053ACFC[player] >= 0x11) {
        return;
    }

    if (x >= SPRITE_X_HIDDEN) {
        x = (x & 0xFF) | ~0xFF;
    }
    if (y >= SPRITE_Y_HIDDEN) {
        s32 highBits = ~0xFF;
        highBits |= y;
        y = highBits;
    }
    tile = (sprite->mTileHigh << 8) | sprite->mTileLow;

    if (lbl_80506DC8[screen][player]) {
        params.mPaletteMap.unk_0x10.rgba.a = 0xA0;
    }
    if ((playerMask >> player) & 1) {
        for (int i = 0; i < 16; i++) {
            params.mPaletteMap.mEntries[i] = 7;
        }
    } else {
        params.mPaletteMap.mEntries[7] = player + 12;
    }
    if (fn_80237060(player) >= 2) {
        params.mPaletteMap.mEntries[10] = 6;
    }

    pos.x = x;
    pos.y = y;
    pos.z = 0.0f;
    if (lbl_8053ACFC[player] != 0) {
        fn_80046D7C(mtx, 1.0f - 0.75f * lbl_8053ACFC[player] / 16.0f, 1.0f, 1.0f + lbl_8053ACFC[player] / 16.0f);
    } else if (lbl_80506DB8[screen][player] == 1) {
        fn_80046D7C(mtx, 1.0f, 1.0f, 0.5f);
    } else {
        fn_80046D7C(mtx, 1.0f, 1.0f, 1.0f);
    }

    params.unk_0x2C = 0;
    params.unk_0x26 = 0;
    params.unk_0x2D = 0;
    if (!arg4) {
        params.unk_0x34 = 2;
    }
    params.unk_0x1F = 0;
    params.unk_0x38 = 0;
    params.mMtx = &mtx;

    void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80471208);
    fn_802F86CC(lbl_8053AB10->unk_0x20, &pos, sob, tile, 1.0f, 1.0f, &params);
}
