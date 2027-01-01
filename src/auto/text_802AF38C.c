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

struct UnkActor_802AF38C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234; // animation frame
    /* 0x238 */ s32 unk_0x238; // selects the animation
    /* 0x23C */ s32 unk_0x23C;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_802F86CC.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ s32 unk_0x18;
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
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_8046CA50[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_80540960;

void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, bool arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_802AF38C(UnkActor_802AF38C* self);
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->unk_0x10 = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.unk_0x10 = -1;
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

void fn_802AF38C(UnkActor_802AF38C* self) {
    UnkDrawParams params;
    BOOL flag;

    UnkDrawParams_init(&params);
    flag = self->unk_0x23C != 0;

    if (self->unk_0x238 == 2) {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, 0x1C2, flag, 2, -1, 1, 0, 0);
    } else if (self->unk_0x238 == 3) {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x234 + 0x2D5, flag, 2, -1, 1, 0, 0);
    } else if (self->unk_0x238 == 4) {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x234 + 0x2EE, flag, 2, -1, 1, 0, 0);
    } else if (self->unk_0x238 == 5) {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x234 + 0x2F7, flag, 2, -1, 1, 0, 0);
    } else if (self->unk_0x238 == 6) {
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x234 + 0x129, flag, 2, -1, 1, 0, 0);
    } else {
        s32 index = self->unk_0x234 + 0x70;

        if (self->mLayer < 8) {
            void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046CA50);
            fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_80540960, lbl_80540960, &params);
        }
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x234 + 0x70, flag, 2, -1, 1, 0, 0);
    }
}
