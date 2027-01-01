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

// Same actor as UnkStruct_8036C250 (text_8036C250.c)
struct UnkActor_8036AC58 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x198 - 0x13C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x23C - 0x19C];
    /* 0x23C */ s32 mState;
    /* 0x240 */ s32 unk_0x240; // step of the state
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 mFade; // 0: opaque, 255: invisible
    /* 0x250 */ u8 unk_0x250[0x264 - 0x250];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ u8 unk_0x268[0x270 - 0x268];
    /* 0x270 */ u8 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0x328 - 0x278];
    /* 0x328 */ s32 unk_0x328; // added to the sprite index
};

union UnkColor {
    s32 value;
    struct {
        u8 r, g, b, a;
    } rgba;
};

// Palette remapping: entry i is the palette drawn in place of palette i.
struct UnkPaletteMap {
    /* 0x00 */ u8 mEntries[16];
    /* 0x10 */ UnkColor mColor;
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
extern const char lbl_80474E48[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_80542C58;    /* 1.0f */

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_8036AC58(UnkActor_8036AC58* self, s32 index);
}

static inline void UnkColor_set(UnkColor* self, u8 r, u8 g, u8 b, u8 a) {
    self->rgba.r = r;
    self->rgba.g = g;
    self->rgba.b = b;
    self->rgba.a = a;
}

static inline void UnkPaletteMap_init(UnkPaletteMap* self) {
    u8 i;

    self->mColor.value = -1;
    self->unk_0x14 = -1;
    for (i = 0; i < 16; i++) {
        self->mEntries[i] = i;
    }
}

static inline void UnkDrawParams_init(UnkDrawParams* self) {
    UnkPaletteMap_init(&self->mPaletteMap);
    self->mPaletteMap.mColor.value = -1;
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

// Steps drawn with the animated sprites that start at 0x1B3
static inline bool isAnimated(const UnkActor_8036AC58* self) {
    return self->unk_0x240 == 0x1C || self->unk_0x240 == 0x1D || self->unk_0x240 == 0x1E || self->unk_0x240 == 0x21 ||
           self->unk_0x240 == 0x22 || self->unk_0x240 == 0x23;
}

static inline void drawShadow(UnkActor_8036AC58* self, s32 index, UnkDrawParams* params) {
    if (self->unk_0x138 == NULL) {
        fn_801EF830(self->mLayer, &self->mPos, params, 7, lbl_80474E48, index, 0);
    }
}

static inline void drawSob(s32 layer, Vec3f* pos, const char* sobName, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', sobName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, lbl_80542C58, lbl_80542C58, params);
    }
}

static inline void drawSprite(UnkActor_8036AC58* self, const char* sobName, s32 index, UnkDrawParams* params) {
    s32 layer = self->mLayer;
    Vec3f* pos = &self->mPos;

    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', sobName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, lbl_80542C58, lbl_80542C58, params);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
void fn_8036AC58(UnkActor_8036AC58* self, s32 index) {
    if (self->unk_0x270 == 1 && self->unk_0x274 < 0x80) {
        return;
    }

    UnkDrawParams params;

    UnkDrawParams_init(&params);
    if (self->mState != 5 || self->unk_0x240 < 0x1E || self->unk_0x240 >= 0x21) {
        if (self->unk_0x240 == 0x1C || self->unk_0x240 == 0x1D || self->unk_0x240 == 0x1E || self->unk_0x240 == 0x21 ||
            self->unk_0x240 == 0x22 || self->unk_0x240 == 0x23) {
            drawShadow(self, self->mFrame + 0x1B3, &params);
        } else {
            drawShadow(self, index + self->unk_0x328, &params);
        }
    } else {
        if (self->mFade < 0xC0) {
            drawShadow(self, index + self->unk_0x328, &params);
        }
        UnkColor_set(&params.mPaletteMap.mColor, 255, 255, 255, 255 - self->mFade);
    }

    if (self->unk_0x240 == 0x1C || self->unk_0x240 == 0x1D || self->unk_0x240 == 0x1E || self->unk_0x240 == 0x21 ||
        self->unk_0x240 == 0x22 || self->unk_0x240 == 0x23) {
        s32 layer = self->mLayer;
        s32 sprite = self->mFrame + 0x1B3;
        Vec3f* pos = &self->mPos;
        drawSob(layer, pos, lbl_80474E48, sprite, &params);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->mFrame + 0x1B3, 0, 1, -1, 0, 0, 0);
    } else {
        s32 layer = self->mLayer;
        s32 sprite = index + self->unk_0x328;
        Vec3f* pos = &self->mPos;
        drawSob(layer, pos, lbl_80474E48, sprite, &params);
        fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, index + self->unk_0x328, 0, 1, -1, 0, 0, 0);
    }
}
#pragma cplusplus reset
