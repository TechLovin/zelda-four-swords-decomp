// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma readonly_strings on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef f32 Mtx[3][4];

// Tables of this actor's original file; the texture names below follow them in .rodata.
const Vec2f lbl_8046CAD0[4] = { { 16.0f, 0.0f }, { -16.0f, 0.0f }, { 0.0f, 16.0f }, { 0.0f, -16.0f } };
const s32 lbl_8046CAF0[4] = { 4, 3, 3, 3 };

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

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkActor_802B6DAC {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x248 - 0x238];
    /* 0x248 */ const char* unk_0x248; // the first letter selects the texture

    char getType() const { return unk_0x248[0]; }
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_801EFD34.
struct UnkDrawParams {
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
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80540A88;
extern const f32 lbl_80540A8C;

void fn_801EFD34(UnkActor_802B6DAC* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void fn_802B6DAC(UnkActor_802B6DAC* self);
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

void fn_802B6DAC(UnkActor_802B6DAC* self) {
    if (self->mState == 1 || self->mState >= 3) {
        UnkDrawParams params;
        char type;

        UnkDrawParams_init(&params);
        params.unk_0x1C = 0;
        params.unk_0x1D = 1;

        type = self->unk_0x248[0];
        if (type == 'r' || type == 's' || type == 'y') {
            fn_801EFD34(self, lbl_8053AAF8->unk_0xA4->getResource('TIMG', "wood_ura.bti"), &params, 7, lbl_80540A88, lbl_80540A8C, lbl_80540A88);
        } else if (type == 'l' || type == 'x' || type == 'p') {
            fn_801EFD34(self, lbl_8053AAF8->unk_0xA4->getResource('TIMG', "wood_yasi.bti"), &params, 7, lbl_80540A88, lbl_80540A8C, lbl_80540A88);
        } else if (type == 'u') {
            fn_801EFD34(self, lbl_8053AAF8->unk_0xA4->getResource('TIMG', "wood_yuki.bti"), &params, 7, lbl_80540A88, lbl_80540A8C, lbl_80540A88);
        } else {
            fn_801EFD34(self, lbl_8053AAF8->unk_0xA4->getResource('TIMG', "wood_omote.bti"), &params, 7, lbl_80540A88, lbl_80540A8C, lbl_80540A88);
        }
    }
}
