// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef f32 Mtx[3][4];

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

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

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ void* unk_0x2C;
};

class UnkActor_80142684 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x94 - 0x18];
    /* 0x094 */ u16 mType;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x254 - 0x234];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x25C - 0x258];
    /* 0x25C */ s32 mFrame;
    /* 0x260 */ u8 unk_0x260[0x270 - 0x260];
    /* 0x270 */ f32 mAlpha;
};

union UnkColor {
    s32 value;
    GXColor rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor unk_0x10;
    /* 0x14 */ UnkColor unk_0x14;
};

// Optional draw parameters of fn_801EFD34 and fn_801F06F0.
struct UnkDrawParams {
    /* 0x00 */ UnkPaletteMap mPaletteMap;
    /* 0x18 */ Mtx* mMtx;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D;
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
extern const char* lbl_8049F318[6]; /* texture names */
extern const char lbl_80465B50[];   /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053CF28;      /* 40.0f */
extern const f32 lbl_8053CF2C;
extern const f32 lbl_8053CF30;
extern const f32 lbl_8053CF34;
extern const f32 lbl_8053CF38;

void fn_80158B5C(void* arg0, s32 layer, Vec3f* pos, GXColor color, f32 size);
void fn_801EFD34(UnkActor_80142684* self, void* texture, UnkDrawParams* params, s32 arg3, f32 offsetX, f32 offsetY, f32 offsetZ);
void fn_801F06F0(UnkActor_80142684* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6);
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = lbl_8053CF34;
    mtx[1][3] = lbl_8053CF34;
    mtx[2][3] = lbl_8053CF34;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053CF34;
    mtx[0][2] = lbl_8053CF34;
    mtx[1][0] = lbl_8053CF34;
    mtx[1][1] = y;
    mtx[1][2] = lbl_8053CF34;
    mtx[2][0] = lbl_8053CF34;
    mtx[2][1] = lbl_8053CF34;
    mtx[2][2] = z;
}

/* sets the 3x3 part to a scale along x */
static inline void Mtx_setScaleX(Mtx mtx, f32 x) {
    mtx[0][0] = x;
    mtx[0][1] = lbl_8053CF34;
    mtx[0][2] = lbl_8053CF34;
    mtx[1][0] = lbl_8053CF34;
    mtx[1][1] = lbl_8053CF30;
    mtx[1][2] = lbl_8053CF34;
    mtx[2][0] = lbl_8053CF34;
    mtx[2][1] = lbl_8053CF34;
    mtx[2][2] = lbl_8053CF30;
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

static inline void drawShadow(s32 layer, Vec3f* pos, GXColor color, f32 size) {
    fn_80158B5C(lbl_8053AB10->unk_0x2C, layer, pos, color, size);
}

extern "C" void fn_80142684(UnkActor_80142684* self) {
    if ((self->unk_0x254 != 0 || self->mType < 4 || self->mType > 7 || self->unkVirtual_0x34()) && self->mType != 8) {
        if (self->unk_0x230 == 1 || self->unk_0x230 == 0) {
            UnkDrawParams params;
            Mtx mtx;
            GXColor color;

            UnkDrawParams_init(&params);
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = 0x80;
            drawShadow(self->mLayer, &self->mPos, color, lbl_8053CF28);

            params.mPaletteMap.unk_0x10.rgba.a = self->mAlpha;
            params.unk_0x30 = 9;
            if (self->mType == 3 || self->mType == 7) {
                s32 index = self->mFrame;
                f32 scaleX = lbl_8053CF2C;
                void* texture;

                if (index > 5) {
                    scaleX = lbl_8053CF30;
                    index -= 6;
                }
                Mtx_setScale(mtx, scaleX, lbl_8053CF30, lbl_8053CF30);
                Mtx_clearTranslation(mtx);
                params.mMtx = &mtx;
                texture = lbl_8053AAF8->unk_0xA4->getResource('TIMG', lbl_8049F318[index]);
                fn_801EFD34(self, texture, &params, 7, lbl_8053CF34, lbl_8053CF38, lbl_8053CF34);
            } else {
                fn_801F06F0(self, lbl_80465B50, self->mFrame + 0x84, lbl_8053CF30, lbl_8053CF30, &params, 7);
            }
        }
    }
}
