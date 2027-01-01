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
}; // size 0x4

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// Same object as UnkActor_801A8CB8 (text_801A8CB8.c)
class UnkActor_801A81F4 {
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
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x240 - 0x94];
    /* 0x240 */ s32 unk_0x240[8];
    /* 0x260 */ s32 mFrame; // 0 - 2
    /* 0x264 */ u8 unk_0x264[0x26C - 0x264];
    /* 0x26C */ f32 mScale;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 mTrailAlpha; // alpha the trail starts with
    /* 0x278 */ u8 unk_0x278[0x294 - 0x278];
    /* 0x294 */ Vec3f mPosHistory[40];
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

// Optional draw parameters of fn_801F02BC.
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
extern const char lbl_80468518[]; /* "enemy_both2_sob.bin" */

void fn_801F02BC(UnkActor_801A81F4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params, s32 arg6,
                 s32 arg7, u8 arg8);
}

static inline BOOL isZero(f32 value) {
    return value == 0.0f;
}

static inline void Mtx_clearTranslation(Mtx mtx) {
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

/* sets the 3x3 part to a scale */
static inline void Mtx_setScale(Mtx mtx, f32 x, f32 y, f32 z) {
    mtx[0][0] = x;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[1][0] = 0.0f;
    mtx[1][1] = y;
    mtx[1][2] = 0.0f;
    mtx[2][0] = 0.0f;
    mtx[2][1] = 0.0f;
    mtx[2][2] = z;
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
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801A81F4(UnkActor_801A81F4* self) {
    UnkDrawParams params;
    Mtx mtx;

    UnkDrawParams_init(&params);
    Mtx_clearTranslation(mtx);
    if (self->unk_0x240[6] != 0 || (self->mParams >> 27) == 0 || self->unkVirtual_0x34()) {
        f32 x, y, z;
        f32 scale, alpha;
        s32 frame;

        params.mPaletteMap.mEntries[4] = 3;
        params.unk_0x1D = 2;
        Mtx_setScale(mtx, self->mScale, self->mScale, self->mScale);
        params.mMtx = &mtx;
        fn_801F02BC(self, lbl_80468518, self->mFrame + 0x155, 1.0f, 1.0f, &params, 7, 0, 0);

        // trail: the older the position, the smaller and fainter
        scale = self->mScale;
        alpha = self->mTrailAlpha;
        frame = self->mFrame;
        params.mPaletteMap.mEntries[4] = 5;
        params.unk_0x1D = 1;
        x = self->mPos.x;
        y = self->mPos.y;
        z = self->mPos.z;
        for (s32 i = 1; i < 40; i++) {
            if (0.0f != self->mPosHistory[i].z) {
                scale *= 0.95f;
                if (scale < 0.5f) {
                    scale = 0.5f;
                }
                alpha -= 2.0f;
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                params.mPaletteMap.unk_0x10.rgba.a = alpha;
                Mtx_setScale(mtx, scale, scale, scale);
                params.mMtx = &mtx;
                frame--;
                if (frame < 0) {
                    frame = 2;
                }
                self->mPos.x = self->mPosHistory[i].x;
                self->mPos.y = self->mPosHistory[i].y;
                self->mPos.z = self->mPosHistory[i].z;
                fn_801F02BC(self, lbl_80468518, frame + 0x155, 1.0f, 1.0f, &params, 7, 0, 0);
            }
        }
        self->mPos.x = x;
        self->mPos.y = y;
        self->mPos.z = z;
    }
}
#pragma cplusplus reset
