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
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0xC8 - 0xC5];
    /* 0x0C8 */ s32 unk_0x0C8; /* player index */
    /* 0x0CC */ u8 unk_0x0CC[0x198 - 0xCC];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x25C - 0x240];
    /* 0x25C */ s32 mPlayer;
    /* 0x260 */ u8 unk_0x260[0x264 - 0x260];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ u8 unk_0x268[0x26C - 0x268];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0x288 - 0x270];
    /* 0x288 */ u8 mAlpha;
    /* 0x289 */ u8 unk_0x289[0x290 - 0x289];
    /* 0x290 */ s32 mType;
    /* 0x294 */ u8 unk_0x294[0x2A1 - 0x294];
    /* 0x2A1 */ u8 unk_0x2A1;
    /* 0x2A2 */ u8 unk_0x2A2[0x2A7 - 0x2A2];
    /* 0x2A7 */ u8 mIsHidden;
    /* 0x2A8 */ u8 unk_0x2A8;
} UnkActor;

typedef union UnkColor {
    s32 rgba;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} UnkColor;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0.
typedef struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s8 unk_0x1C;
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
} UnkDrawParams;

extern const char lbl_80471A78[]; /* "enemy_both2_sob.bin" */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541E9C; /* 0.0f */
extern const f32 lbl_80541EBC; /* 1.0f */

void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.rgba = -1;
    self->unk_0x14.rgba = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.rgba = -1;
    self->mPaletteMap.unk_0x14.rgba = 0;
    self->unk_0x18 = 0;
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

void fn_8032F4A8(UnkActor* self) {
    if (self->mIsHidden != 1 && self->mAlpha != 0) {
        UnkDrawParams params;
        u8 isColored;
        s32 priority;
        s32 tint;

        UnkDrawParams_init(&params);
        isColored = 0;
        priority = 7;
        tint = 0;
        if (lbl_80541E9C == self->mPos.z) {
            s32 type = fn_8022461C(&self->mPos, self->mLayer);
            if (type == 0x39) {
                priority = 0;
            }
        }
        params.unk_0x20 = 0;
        if (self->unk_0x2A8 == 1 && self->mPlayer >= 0 && self->mPlayer <= 3) {
            tint = self->mPlayer + 1;
        }
        switch (tint) {
            case 1:
                params.mPaletteMap.unk_0x14.c.g = 20;
                params.mPaletteMap.unk_0x10.c.r = 200;
                params.mPaletteMap.unk_0x10.c.b = 150;
                break;
            case 2:
                params.mPaletteMap.unk_0x14.c.r = 20;
                params.mPaletteMap.unk_0x10.c.g = 200;
                params.mPaletteMap.unk_0x10.c.b = 170;
                break;
            case 3:
                params.mPaletteMap.unk_0x14.c.b = 20;
                params.mPaletteMap.unk_0x10.c.r = 180;
                params.mPaletteMap.unk_0x10.c.g = 200;
                break;
            case 4:
                params.mPaletteMap.unk_0x14.c.r = 20;
                params.mPaletteMap.unk_0x14.c.b = 20;
                params.mPaletteMap.unk_0x10.c.g = 195;
                break;
        }
        if (self->mState == 3) {
            params.unk_0x1D = 1;
            params.unk_0x1C = 1;
            if (self->mType != 0 && !(self->unk_0x26C & 8)) {
                params.mPaletteMap.mEntries[11] = 9;
            }
        } else {
            if (self->mType != 0 && self->mType != 6) {
                params.mPaletteMap.mEntries[11] = 9;
            }
            if (self->unk_0x23C != 0) {
                params.unk_0x30 = 0x11;
            }
        }
        if (self->unk_0x0C4 != 0) {
            priority = -1;
            params.mPaletteMap.unk_0x10.c.a = self->mAlpha;
            params.unk_0x1D = fn_8023CB24(self->unk_0x0C8) + 1;
            params.unk_0x1C = fn_8023CA88(self->unk_0x0C8);
            isColored = 1;
        }
        if (self->mState == 10) {
            if (lbl_8053AAF8->unk_0x7F == 1) {
                params.unk_0x1D = fn_8023CB24(self->mPlayer) + 1;
                params.unk_0x1C = fn_8023CA88(self->mPlayer);
                if (self->mType != 2) {
                    fn_801F06F0(self, lbl_80471A78, self->mFrame + 0x11, lbl_80541EBC, lbl_80541EBC, &params, -1);
                    fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, 0x11, 0, 2, -1, 1, 0, 0);
                } else {
                    fn_801F06F0(self, lbl_80471A78, self->mFrame + 0x1D, lbl_80541EBC, lbl_80541EBC, &params, -1);
                    fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, 0x1D, 0, 2, -1, 1, 0, 0);
                }
            }
        } else if (self->mType == 2 || ((self->mType == 0 || self->mType == 6 || self->mType == 1) && self->unk_0x2A1 == 1)) {
            fn_801F06F0(self, lbl_80471A78, self->mFrame + 0x2C7, lbl_80541EBC, lbl_80541EBC, &params, priority);
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + 0x2C7, 0, 2, -1, isColored, 0, 0);
        } else {
            fn_801F06F0(self, lbl_80471A78, self->mFrame + 0x2AF, lbl_80541EBC, lbl_80541EBC, &params, priority);
            fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + 0x2AF, 0, 2, -1, isColored, 0, 0);
        }
    }
}
