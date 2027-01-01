// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec;

typedef struct UnkActor_801791B0 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec mPosition;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0x344 - 0x94];
    /* 0x344 */ f32 unk_0x344; // radius
    /* 0x348 */ u8 unk_0x348[0x34C - 0x348];
    /* 0x34C */ Vec unk_0x34C;
} UnkActor_801791B0;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
} UnkStruct_8053AB10;

// Palette remapping: entry i is the palette drawn in place of palette i.
typedef struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
} UnkPaletteMap;

// Optional draw parameters of fn_801F06F0 and fn_801F02BC.
typedef struct UnkDrawParams {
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
} UnkDrawParams;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80466868[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053DC20; /* 1.0f */
extern const f32 lbl_8053DC24; /* 0.7f */

/* The original is C++: the colors are temporaries built in the calls. */
#pragma cplusplus on

/* JUtility::TColor */
struct JUTColor {
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }

    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

extern "C" {
void fn_80158624(void* self, Vec* from, Vec* to, f32 radius, JUTColor color);
void fn_801F06F0(UnkActor_801791B0* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
void fn_801F02BC(UnkActor_801791B0* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, s32 arg8);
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

static inline void UnkActor_drawCone(UnkActor_801791B0* self, f32 radius, u32 rgba) {
    JUTColor color(rgba);

    fn_80158624(lbl_8053AB10->unk_0x2C, &self->unk_0x34C, &self->mPosition, radius, color);
}

extern "C" void fn_801791B0(UnkActor_801791B0* self) {
    if (self->unk_0x90 == 0xD) {
        UnkDrawParams params;

        UnkDrawParams_init(&params);
        params.unk_0x1D = -1;
        fn_801F06F0(self, lbl_80466868, 0x431, lbl_8053DC20, lbl_8053DC20, &params, -1);
        fn_801F02BC(self, lbl_80466868, 0x431, lbl_8053DC20, lbl_8053DC20, &params, -1, 0, 0);
    } else {
        fn_80158624(lbl_8053AB10->unk_0x2C, &self->unk_0x34C, &self->mPosition, lbl_8053DC24 * self->unk_0x344, JUTColor(0x3F3F1F7F));
        fn_80158624(lbl_8053AB10->unk_0x2C, &self->unk_0x34C, &self->mPosition, self->unk_0x344, JUTColor(0x3F3F1F3F));
    }
}
