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

struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
};

struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
};

/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

/* JGeometry::TVec2<f32> */
struct TVec2 {
    void set(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

/* JGeometry::TBox2<f32> */
struct TBox2 {
    TBox2(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }

    /* 0x0 */ TVec2 i;
    /* 0x8 */ TVec2 f;
};

struct Vec3f {
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkStruct_80405B10 {
    /* 0x000 */ u8 unk_0x000[0x380];
    /* 0x380 */ s32 unk_0x380; /* animation timer */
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

// Optional draw parameters of fn_802F86CC.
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
extern const s32 lbl_8048CB58[4];  /* { 0, 1, 2, 1 }: animation frames */
extern const char lbl_8048CC2C[];  /* "enemy_both2_sob.bin" */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern JUTVideo* lbl_8053A980;     /* JUTVideo::sManager */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438BC;
extern const f32 lbl_805438E0; /* 256.0f */
extern const f32 lbl_805438E4;
extern const f32 lbl_805438E8; /* 5.0f */
extern const f32 lbl_805438EC; /* 16.0f */
extern const f32 lbl_805438F0; /* 3.0f */
extern const f32 lbl_805438F4; /* 32.0f */

void fn_8005E8DC(s32 tevStage); /* GXSetTevDirect */
void fn_8013B414(UnkStruct_8053AB10* self, const TBox2& bounds, s32 arg2);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
}

static inline int getFbWidth(JUTVideo* video) {
    return video->mRenderObj->fbWidth;
}

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline f32 sinShort(u16 angle) {
    return lbl_8052EBC0[angle >> 5].sin;
}

static inline f32 getSin(s32 index) {
    return lbl_8052EBC0[index & 0x7FF].sin;
}

static inline void drawSprite(Vec3f* pos, const char* fileName, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params) {
    void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', fileName);
    fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, scaleX, scaleY, params);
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
extern "C" void fn_80406F68(UnkStruct_80405B10* self, f32 x, f32 y) {
    UnkDrawParams params;
    Vec3f pos;

    UnkDrawParams_init(&params);

    s32 frame = self->unk_0x380 % 40 / 10;
    s32 timer = self->unk_0x380;

    TBox2 bounds(lbl_80543898, lbl_80543898, lbl_805438E0, lbl_805438E4);
    fn_8013B414(lbl_8053AB10, bounds, 1);

    pos.x = x * (lbl_805438E0 / getFbWidth(lbl_8053A980));
    pos.y = y * (lbl_805438E4 / getEfbHeight(lbl_8053A980)) - lbl_805438E8;
    pos.z = lbl_80543898;

    fn_8005E8DC(0);
    fn_8005E8DC(1);
    fn_8005E8DC(2);
    fn_8005E8DC(3);

    params.unk_0x26 = 0;
    params.mPaletteMap.mEntries[2] = 2;
    Vec3f shadowPos;
    shadowPos.set(pos.x, pos.y + getSin(timer % 128 * 64), pos.z);
    drawSprite(&shadowPos, lbl_8048CC2C, 0xC6, lbl_805438BC, lbl_805438BC, &params);

    pos.x -= lbl_805438EC;
    pos.y += lbl_805438F0;
    params.mPaletteMap.mEntries[2] = 3;
    drawSprite(&pos, lbl_8048CC2C, lbl_8048CB58[frame] + 0xC0, lbl_805438BC, lbl_805438BC, &params);

    pos.x += lbl_805438F4;
    params.mPaletteMap.mEntries[2] = 4;
    drawSprite(&pos, lbl_8048CC2C, lbl_8048CB58[frame] + 0xC3, lbl_805438BC, lbl_805438BC, &params);
}
#pragma cplusplus reset
