// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ u8 unk_0x24[0x2C - 0x24];
    /* 0x2C */ void* unk_0x2C;
};

struct UnkActor_8016545C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 unk_0x090; // player index
    /* 0x094 */ u16 unk_0x094; // type
    /* 0x096 */ u8 unk_0x096[0x198 - 0x96];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 mAlpha;
    /* 0x238 */ u8 unk_0x238[0x24C - 0x238];
    /* 0x24C */ s32 unk_0x24C; // timer, blinks below 50
    /* 0x250 */ u8 unk_0x250[0x268 - 0x250];
    /* 0x268 */ s32 unk_0x268; // animation frame
};

union UnkColor {
    s32 value;
    GXColor color;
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
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_8046630C[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_8053D7C0;
extern const f32 lbl_8053D7C4;

void fn_80158B5C(void* arg0, s32 layer, Vec3f* pos, GXColor color, f32 size);
u8 fn_8022B160(void);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_8016545C(UnkActor_8016545C* self);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14.value = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14.value = 0;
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

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
}

void fn_8016545C(UnkActor_8016545C* self) {
    if (self->unk_0x094 == 3) {
        return;
    }
    if (self->unk_0x24C >= 50 || !(self->unk_0x24C & 2)) {
        UnkDrawParams params;
        s32 index;
        s32 base;

        UnkDrawParams_init(&params);
        params.mPaletteMap.unk_0x10.color.a = self->mAlpha;
        params.unk_0x1D = 1;
        if (fn_8022B160() == 1) {
            switch (self->unk_0x090) {
                case 0:
                    params.unk_0x30 = 0;
                    break;
                case 1:
                    params.unk_0x30 = 1;
                    break;
                case 2:
                    params.unk_0x30 = 2;
                    break;
                case 3:
                    params.unk_0x30 = 3;
                    break;
            }
        }
        index = self->unk_0x268 + 0x4C;
        if (self->mLayer < 8) {
            void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046630C);
            fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_8053D7C0, lbl_8053D7C0, &params);
        }
        base = 0x4C;
        if ((self->unk_0x094 == 0 || self->unk_0x094 == 4) && self->mState == 0) {
            base = 0x2DF;
        }
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, base + self->unk_0x268, 0, 2, -1, 0, 0, 0);
    }
    if ((self->unk_0x094 == 2 || self->unk_0x094 == 4) && self->mState != 4) {
        GXColor color;

        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0x80;
        drawShadow(self->mLayer, &self->mPos, color, lbl_8053D7C4);
    }
}
