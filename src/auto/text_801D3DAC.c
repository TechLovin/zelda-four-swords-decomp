// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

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

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

// Same actor as in text_801D41B8.c
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x198 - 0x13C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x560 - 0x250];
    /* 0x560 */ s32 unk_0x560; // palette, 4: default
};

struct UnkColor {
    UnkColor() { set(0xFFFFFFFF); }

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

// Optional draw parameters of fn_801F06F0, fn_801EF830 and fn_802F86CC.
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
}; // size 0x3C

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80469488[]; /* "player_sob.bin" */
extern const s32 lbl_8053EDF8;    /* duration of the fade out */
extern const s32 lbl_8053EDFC;    /* duration of the fade in */

void fn_801CD0D0(const Vec3f* pos, Vec3f* result);
void fn_801EF574(const char* fileName, s32 index, const Vec3f* pos, const UnkDrawParams* baseParams);
void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_801F06F0(UnkActor* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
UnkScene* fn_802D6A9C(void);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
s32 fn_80307830(s32 arg0, s32 layer, Vec3f* pos, s32 tile, u8 arg4, u8 arg5, u8 arg6, u8 arg7);
void fn_801D3DAC(UnkActor* self, s32 index);
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 isSideView(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

static inline void drawSob(s32 layer, Vec3f* pos, const char* sobName, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', sobName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, 1.0f, 1.0f, params);
    }
}

void fn_801D3DAC(UnkActor* __restrict self, s32 index) {
    UnkDrawParams params;

    params.unk_0x30 = 0xE;
    params.unk_0x2E = 0x40;
    if (isSideView(self->mLayer)) {
        params.unk_0x1F = 0;
    }

    s32 playerPalette = self->unk_0x560;
    if (playerPalette != 4 && (self->mState == 8 || self->mState == 9)) {
        // cross-fade between the default palette and the player's own
        if (self->mState == 8) {
            params.mPaletteMap.unk_0x10.a = 255;
        } else {
            params.mPaletteMap.unk_0x10.a = 255.0f - 255.0f * self->mTimer / lbl_8053EDF8;
        }
        if (params.mPaletteMap.unk_0x10.a != 0) {
            fn_801F06F0(self, lbl_80469488, index, 1.0f, 1.0f, &params, 7);
        }

        params.mPaletteMap.mEntries[7] = self->unk_0x560 + 0xC;
        if (self->mState == 8) {
            params.mPaletteMap.unk_0x10.a = 255.0f * self->mTimer / lbl_8053EDFC;
        } else {
            params.mPaletteMap.unk_0x10.a = 255;
        }
        if (params.mPaletteMap.unk_0x10.a != 0) {
            fn_801F06F0(self, lbl_80469488, index, 1.0f, 1.0f, &params, 7);
        }
    } else {
        if (playerPalette != 4 && self->mState > 8 && self->mState != 0x29) {
            params.mPaletteMap.mEntries[7] = playerPalette + 0xC;
        }
        if (self->mState == 0x10) {
            if (self->unk_0x138 == NULL) {
                fn_801EF830(self->mLayer, &self->mPos, &params, 7, lbl_80469488, index, 0);
            }
            drawSob(self->mLayer, &self->mPos, lbl_80469488, index, &params);
            if (self->mLayer == 8) {
                Vec3f pos;

                fn_801CD0D0(&self->mPos, &pos);
                fn_801EF574(lbl_80469488, index, &pos, &params);
            }
        } else {
            fn_801F06F0(self, lbl_80469488, index, 1.0f, 1.0f, &params, 7);
        }
    }

    u8 palette = self->unk_0x560;
    if (self->mState == 0x29) {
        palette = 4;
    }
    fn_80307830(self->unk_0x198, self->mLayer, &self->mPos, index, 0, 1, 0, palette);
}
