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

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ Vec2f from;
    /* 0x8 */ Vec2f to;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkActor_80146C28 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 mKind;
    /* 0x094 */ u8 unk_0x094[0x248 - 0x94];
    /* 0x248 */ s32 mAlpha;
    /* 0x24C */ s32 unk_0x24C; // animation frame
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

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80465BD8[]; /* "enemy_gc_sob.bin" */
extern const char lbl_80465BEC[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_8053D078;

void fn_801EF574(const char* fileName, s32 index, const Vec3f* pos, const UnkDrawParams* baseParams);
void fn_801F02BC(UnkActor_80146C28* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
void fn_801F06F0(UnkActor_80146C28* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
UnkScene* fn_802D6A9C(void);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80146C28(UnkActor_80146C28* self);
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

void fn_80146C28(UnkActor_80146C28* self) {
    UnkDrawParams params;

    UnkDrawParams_init(&params);
    params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;
    switch (self->mKind) {
        case 0:
            if (self->mLayer == 8) {
                UnkBox box = fn_802D6A9C()->unk_0xCC;
                Vec3f pos;

                pos.x = self->mPos.x;
                pos.y = self->mPos.y;
                pos.z = self->mPos.z;
                pos.x += box.from.x;
                pos.y += box.from.y;
                fn_801EF574(lbl_80465BD8, 0x25, &pos, &params);
                fn_801F02BC(self, lbl_80465BEC, 0x317, lbl_8053D078, lbl_8053D078, &params, 1, 0, 0);
            } else {
                fn_801F02BC(self, lbl_80465BD8, 0x25, lbl_8053D078, lbl_8053D078, &params, 1, 0, 0);
            }
            break;
        case 4:
            params.unk_0x30 = 0x11;
            fn_801F06F0(self, lbl_80465BD8, self->unk_0x24C + 0xE5, lbl_8053D078, lbl_8053D078, &params, -1);
            break;
        case 1:
        case 5: {
            s32 index = self->unk_0x24C + 0x4C;
            if (self->mLayer < 8) {
                void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80465BEC);
                fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_8053D078, lbl_8053D078, &params);
            }
            break;
        }
        case 2:
            fn_801F02BC(self, lbl_80465BEC, self->unk_0x24C + 0x170, lbl_8053D078, lbl_8053D078, &params, 7, 0, 0);
            break;
        case 3:
            fn_801F02BC(self, lbl_80465BEC, 0x1BA, lbl_8053D078, lbl_8053D078, 0, 0, 0, 0);
            break;
    }
}
