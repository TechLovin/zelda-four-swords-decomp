// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

struct Vec3f {
    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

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
};

struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; // row of the offset tables
    /* 0x238 */ u8 unk_0x238[0x250 - 0x238];
    /* 0x250 */ s32 unk_0x250; // animation frame
    /* 0x254 */ s32 unk_0x254[4]; // negative: not drawn
    /* 0x264 */ Vec3f unk_0x264[4];
};

union UnkColor {
    struct {
        u8 r, g, b, a;
    } rgba;
    s32 value;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ s32 unk_0x14;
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

/* Constants of the actor's file, reached through one base address */
struct UnkStruct_8046C658 {
    /* 0x000 */ s32 mOffsetX[7][4];
    /* 0x070 */ s32 mOffsetY[7][4];
    /* 0x0E0 */ u8 unk_0x0E0[0x1BC - 0xE0];
    /* 0x1BC */ char mSobName[0x14]; /* "enemy_gc_sob.bin" */
};

extern "C" {
extern const UnkStruct_8046C658 lbl_8046C658;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10.value = -1;
    self->mPaletteMap.unk_0x14 = 0;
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

static inline void drawSob(s32 layer, Vec3f* pos, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046C658.mSobName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, 1.0f, 1.0f, params);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802A4780(UnkActor* self) {
    if (self->mState >= 2 && self->mState < 9) {
        UnkDrawParams params;

        UnkDrawParams_init(&params);
        for (s32 i = 0; i < 4; i++) {
            Vec3f pos;

            params.unk_0x1D = -1;
            s32 index = self->unk_0x250 + 0x10D;
            pos.set(self->mPos.x, self->mPos.y, self->mPos.z);
            drawSob(self->mLayer, &pos, index, &params);
        }
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x254[i] >= 0) {
                Vec3f pos;

                params.unk_0x1D = -1;
                s32 index = self->unk_0x250 + 0x10A;
                pos.set(self->unk_0x264[i].x, self->unk_0x264[i].y, self->unk_0x264[i].z);
                drawSob(self->mLayer, &pos, index, &params);
            }
        }
    }
}
#pragma cplusplus reset
