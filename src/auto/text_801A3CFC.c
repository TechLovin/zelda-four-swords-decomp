// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#pragma cplusplus on

typedef f32 Mtx[3][4];

struct UnkColor {
    UnkColor() { set(0xFFFFFFFF); }

    UnkColor& operator=(const UnkColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    void set(u32 rgba) { *(u32*)&r = rgba; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    UnkPaletteMap() {
        for (u8 i = 0; i < 16; i++) {
            mEntries[i] = i;
        }
    }

    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
}; // size 0x18

// Optional draw parameters of fn_801F06F0.
struct UnkDrawParams {
    UnkDrawParams() {
        mPaletteMap.unk_0x10.set(0xFFFFFFFF);
        mPaletteMap.unk_0x14.set(0);
        mMtx = 0;
        unk_0x1C = 0;
        unk_0x1D = 0;
        unk_0x1E = 0;
        unk_0x1F = 1;
        unk_0x20 = 1;
        unk_0x21 = 0;
        unk_0x22 = 0;
        unk_0x23 = 0;
        unk_0x24 = 0;
        unk_0x25 = 0;
        unk_0x26 = 1;
        unk_0x28 = 3;
        unk_0x2C = 1;
        unk_0x2D = 0;
        unk_0x2E = 0;
        unk_0x30 = -1;
        unk_0x34 = 0;
        unk_0x38 = 2;
    }

    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ s8 unk_0x1D;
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
}; // size 0x3C

// Base class of the actors, see text_801F5AE0.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x48];
    /* 0x048 */ f32 unk_0x48; // x scale
    /* 0x04C */ f32 unk_0x4C; // y scale
    /* 0x050 */ u8 unk_0x050[0xA0 - 0x50];
    /* 0x0A0 */ s32 unk_0xA0;
    /* 0x0A4 */ s32 unk_0xA4; // frames left, shakes when below 100
    /* 0x0A8 */ u8 unk_0x0A8[0x120 - 0xA8];
    /* 0x120 */ UnkDrawParams mDrawParams;
};

extern "C" {
extern Mtx lbl_804C6640;       // function-local static matrix
extern s8 lbl_8053ABC8;        // its guard
extern const f32 lbl_8053E5D0; // 1.0f
extern const f32 lbl_8053E5D4; // 0.0f
extern const f32 lbl_8053E5D8; // -1.0f

void fn_80046CFC(Mtx m, f32 x, f32 y, f32 z); // PSMTXTrans
void fn_80046D7C(Mtx m, f32 x, f32 y, f32 z); // PSMTXScale
}

static inline void Mtx_setOffset(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][3] = x;
    mtx[1][3] = y;
    mtx[2][3] = z;
}

static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    fn_80046D7C(mtx, x, y, z);
    Mtx_setOffset(mtx, lbl_8053E5D4, lbl_8053E5D4, lbl_8053E5D4);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801A3CFC(UnkActor* self) {
    UnkDrawParams params;

    if (!lbl_8053ABC8) {
        lbl_8053ABC8 = 1;
    }

    self->mDrawParams = params;
    if (self->unk_0xA0 >= 0 && lbl_8053E5D0 != self->unk_0x48) {
        params.unk_0x30 = 8;
        Mtx_setScale(lbl_804C6640, self->unk_0x48, self->unk_0x4C, self->unk_0x4C);
        params.mMtx = &lbl_804C6640;
        self->mDrawParams = params;
    } else if (self->unk_0xA4 != 0) {
        fn_80046CFC(lbl_804C6640, lbl_8053E5D4, lbl_8053E5D4, lbl_8053E5D4);
        if (self->unk_0xA4 < 100) {
            if (!(self->unk_0xA4 & 2)) {
                Mtx_setOffset(lbl_804C6640, 1.0f, 0.0f, 0.0f);
            } else {
                Mtx_setOffset(lbl_804C6640, -1.0f, 0.0f, 0.0f);
            }
        }
        params.mMtx = &lbl_804C6640;
        self->mDrawParams = params;
    }
}
#pragma cplusplus reset
