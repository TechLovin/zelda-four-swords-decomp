// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkRect {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
    /* 0x8 */ s32 width;
    /* 0xC */ s32 height;

    void set(s32 newX, s32 newY, s32 newWidth, s32 newHeight) {
        x = newX;
        y = newY;
        width = newWidth;
        height = newHeight;
    }
}; // size 0x10

struct GXTexObj {
    /* 0x00 */ u32 dummy[8];
}; // size 0x20

struct GXTlutObj {
    /* 0x0 */ u32 dummy[3];
}; // size 0xC

struct GXRenderModeObj {
    /* 0x0 */ s32 viTVmode;
    /* 0x4 */ u16 fbWidth;
    /* 0x6 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x0 */ void* vtable;
    /* 0x4 */ GXRenderModeObj* mRenderMode;

    u16 getFbWidth() const { return mRenderMode->fbWidth; }
    u16 getEfbHeight() const { return mRenderMode->efbHeight; }
};

// A sprite that fades out and changes its scale while its timer runs
struct UnkTimedSprite {
    /* 0x00 */ s32 mTimer; // 0 if the entry is free
    /* 0x04 */ u8 unk_0x04[0x9C - 0x4];
}; // size 0x9C

// A wave on the ground grid
struct UnkWave {
    /* 0x00 */ s32 mType; // 0 if the entry is free
    /* 0x04 */ u8 unk_0x04[0x28 - 0x4];
}; // size 0x28

struct UnkDrawQueue {
    /* 0x0000 */ u8 unk_0x0000[0x1100];
    /* 0x1100 */ s32 mCount;
}; // size 0x1104

struct UnkDrawList {
    /* 0x0000 */ u8 unk_0x0000[0x88];
    /* 0x0088 */ void* unk_0x88[16];
    /* 0x00C8 */ u8* unk_0xC8[3 * 4]; // palettes
    /* 0x00F8 */ u8 unk_0xF8[0x110 - 0xF8];
    /* 0x0110 */ Vec2f* unk_0x110; // four sets of 16 x 64 texture coordinates
    /* 0x0114 */ u8 unk_0x114[0x12C - 0x114];
    /* 0x012C */ u8 unk_0x12C[4];
    /* 0x0130 */ u8 unk_0x130[0x138 - 0x130];
    /* 0x0138 */ s32 unk_0x138[4];
    /* 0x0148 */ u8 unk_0x148[4];
    /* 0x014C */ u8 unk_0x14C[4];
    /* 0x0150 */ u8 unk_0x150[0x1D0 - 0x150];
    /* 0x01D0 */ UnkRect unk_0x1D0[4]; // one in each corner of the screen
    /* 0x0210 */ u8 unk_0x210[4];
    /* 0x0214 */ u8 unk_0x214;
    /* 0x0215 */ u8 unk_0x215;
    /* 0x0216 */ u8 unk_0x216;
    /* 0x0217 */ u8 unk_0x217[4];
    /* 0x021B */ u8 unk_0x21B[0x22C - 0x21B];
    /* 0x022C */ s32 unk_0x22C;
    /* 0x0230 */ s32 unk_0x230;
    /* 0x0234 */ s32 unk_0x234;
    /* 0x0238 */ u8 unk_0x238[0x248 - 0x238];
    /* 0x0248 */ u8 unk_0x248;
    /* 0x0249 */ u8 unk_0x249[0x25C - 0x249];
    /* 0x025C */ GXTlutObj mTlutObjs[3][4][16];
    /* 0x0B5C */ GXTexObj mTexObjs[3][4][16];
    /* 0x235C */ u8 unk_0x235C[4];
    /* 0x2360 */ u8 unk_0x2360[4];
    /* 0x2364 */ u8 unk_0x2364;
    /* 0x2365 */ u8 unk_0x2365;
    /* 0x2368 */ Vec3f unk_0x2368; // the grid's origin
    /* 0x2374 */ Vec3f unk_0x2374;
    /* 0x2380 */ s32 unk_0x2380; // cells in x
    /* 0x2384 */ s32 unk_0x2384; // cells in y
    /* 0x2388 */ s32 unk_0x2388;
    /* 0x238C */ s32 unk_0x238C;
    /* 0x2390 */ s32 unk_0x2390;
    /* 0x2394 */ s32 unk_0x2394;
    /* 0x2398 */ UnkTimedSprite mTimedSprites[256];
    /* 0xBF98 */ u8 unk_0xBF98;
    /* 0xBF9C */ UnkWave mWaves[16];
    /* 0xC21C */ s32 mWaveCount;
    /* 0xC220 */ UnkDrawQueue unk_0xC220[2];
    /* 0xE428 */ u8 unk_0xE428[0xE450 - 0xE428];
    /* 0xE450 */ u8 unk_0xE450;
    /* 0xE451 */ u8 unk_0xE451;
    /* 0xE454 */ s32 unk_0xE454;
    /* 0xE458 */ f32 unk_0xE458;
    /* 0xE45C */ f32 unk_0xE45C;
    /* 0xE460 */ u8 unk_0xE460;
    /* 0xE461 */ u8 unk_0xE461;
};

extern "C" {
extern JUTVideo* lbl_8053A980;     /* JUTVideo::sManager */
extern const u32 lbl_8046F940[16]; // TLUT names, 0-15
extern const f32 lbl_805414F8;     // 0.0f
extern const f32 lbl_80541510;     // 8.0f
extern const f32 lbl_80541528;     // 0.501f
extern const f32 lbl_8054152C;     // 1.0f / 128.0f
extern const f32 lbl_80541530;     // 1.0f / 512.0f
extern const f32 lbl_80541538;     // 6.98f / 128.0f
extern const f32 lbl_8054153C;     // 6.98f / 512.0f
extern const f32 lbl_80541610;     // 1.8f
extern const f32 lbl_80541614;     // -0.25f

void fn_8005D92C(GXTexObj* obj, void* image, u16 width, u16 height, s32 format, s32 wrapS, s32 wrapT, u8 mipmap,
                 u32 tlutName);                                          /* GXInitTexObjCI */
void fn_8005DCC8(GXTlutObj* obj, void* lut, s32 format, u16 numEntries); /* GXInitTlutObj */
void fn_802FDDD4(UnkDrawList* self);
void fn_802FF798(UnkDrawList* self);
}

void fn_802FF798(UnkDrawList* self) {
    for (int i = 0; i < 4; i++) {
        self->unk_0x235C[i] = 0;
        self->unk_0x2360[i] = 0;
    }
    self->unk_0x2364 = 0;
    self->unk_0x2365 = 1;
    self->unk_0x2368.x = self->unk_0x2368.y = self->unk_0x2368.z = lbl_805414F8;
    self->unk_0x2374.x = self->unk_0x2374.y = self->unk_0x2374.z = lbl_805414F8;
    self->unk_0x2380 = 64;
    self->unk_0x2384 = 64;
    for (int i = 0; i < 256; i++) {
        self->mTimedSprites[i].mTimer = 0;
    }
    self->unk_0xBF98 = 0;
    self->unk_0x2388 = 0;
    for (int i = 0; i < 16; i++) {
        self->mWaves[i].mType = 0;
    }

    for (int y = 0; y < 64; y++) {
        f32 v = lbl_80541530 * (lbl_80541510 * y + lbl_80541528);

        for (int x = 0; x < 16; x++) {
            int i = y * 16 + x;

            self->unk_0x110[i].x = lbl_8054152C * (lbl_80541510 * x + lbl_80541528);
            self->unk_0x110[i].y = v;
            self->unk_0x110[i + 0x400].x = lbl_80541538 + self->unk_0x110[i].x;
            self->unk_0x110[i + 0x400].y = self->unk_0x110[i].y;
            self->unk_0x110[i + 0x800].x = self->unk_0x110[i].x;
            self->unk_0x110[i + 0x800].y = lbl_8054153C + self->unk_0x110[i].y;
            self->unk_0x110[i + 0xC00].x = lbl_80541538 + self->unk_0x110[i].x;
            self->unk_0x110[i + 0xC00].y = lbl_8054153C + self->unk_0x110[i].y;
        }
    }

    self->mWaveCount = 0;
    for (int i = 0; i < 2; i++) {
        self->unk_0xC220[i].mCount = 0;
    }
    fn_802FDDD4(self);

    for (int i = 0; i < 4; i++) {
        self->unk_0x12C[i] = 0;
        self->unk_0x138[i] = 0;
        self->unk_0x148[i] = 0;
        self->unk_0x14C[i] = 0;
        self->unk_0x210[i] = 0;
        self->unk_0x1D0[i].set((i & 1) ? lbl_8053A980->getFbWidth() - 0x60 : 0x18,
                               (i & 2) ? lbl_8053A980->getEfbHeight() - 0x90 : 0x48, 0x48, 0x48);
        self->unk_0x217[i] = 0;
    }
    self->unk_0x216 = 0;
    self->unk_0x214 = 0;
    self->unk_0x215 = 0;
    self->unk_0x22C = -1;
    self->unk_0x230 = -1;
    self->unk_0x234 = 0;
    self->unk_0x248 = 0;
    self->unk_0xE450 = 1;
    self->unk_0xE451 = 1;
    self->unk_0xE458 = lbl_80541610;
    self->unk_0xE45C = lbl_80541614;
    self->unk_0x2390 = 0;
    self->unk_0x2394 = 0;
    self->unk_0xE461 = 1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 16; k++) {
                fn_8005DCC8(&self->mTlutObjs[i][j][k], self->unk_0xC8[i * 4 + j] + k * 0x20, 2, 16);
                fn_8005D92C(&self->mTexObjs[i][j][k], self->unk_0x88[j], 256, 256, 8, 0, 0, 0, lbl_8046F940[k]);
            }
        }
    }
}
