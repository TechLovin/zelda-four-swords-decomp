// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma readonly_strings on

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec; // size 0xC

typedef f32 Mtx[3][4];

// Tables of this actor's original file, by direction; the file names below follow them in .rodata.
const Vec lbl_8046C238[4] = { { 128.0f, 0.0f, 0.0f }, { -128.0f, 0.0f, 0.0f }, { 0.0f, 128.0f, 0.0f }, { 0.0f, -128.0f, 0.0f } };
const Vec lbl_8046C268[4] = { { 28.0f, 0.0f, 0.0f }, { -28.0f, 0.0f, 0.0f }, { 0.0f, 28.0f, 0.0f }, { 0.0f, -28.0f, 0.0f } };
const Vec lbl_8046C298[4] = { { 16.0f, 0.0f, 0.0f }, { -16.0f, 0.0f, 0.0f }, { 0.0f, 16.0f, 0.0f }, { 0.0f, -16.0f, 0.0f } };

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
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

/* same actor as in text_8029B2EC.c */
struct UnkActor_802965BC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0xC4 - 0x70];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C8 */ s32 mPlayer;
    /* 0x0CC */ u8 unk_0x0CC[0x244 - 0xCC];
    /* 0x244 */ s32 unk_0x244; // 0: house, 1: room, else: house 3
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C;
    /* 0x24D */ u8 unk_0x24D[0x2AC - 0x24D];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ u8 unk_0x2B0[0x2B6 - 0x2B0];
    /* 0x2B6 */ u8 unk_0x2B6;
    /* 0x2B7 */ u8 unk_0x2B7;
    /* 0x2B8 */ u8 unk_0x2B8[0x2BB - 0x2B8];
    /* 0x2BB */ u8 unk_0x2BB;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
};

// Optional draw parameters of fn_802F6CF4.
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
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540674; /* 0.0f */
extern const f32 lbl_80540684; /* 48.0f */

void fn_80046CFC(Mtx m, f32 x, f32 y, f32 z); /* PSMTXTrans */
u8 fn_8023CA88(s32 index);
u8 fn_8023CB24(s32 index);
void fn_802F6CF4(void* arg0, Vec3f* pos, void* smp, UnkDrawParams* params);
void fn_802965BC(UnkActor_802965BC* self);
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

static inline void drawSmp(UnkActor_802965BC* self, const char* name, Vec3f* pos, UnkDrawParams* params) {
    if (self->mLayer < 8) {
        void* smp = lbl_8053AAF8->unk_0xA4->getResource('SMP ', name);
        fn_802F6CF4(lbl_8053AB10->unk_0x20, pos, smp, params);
    }
}
