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

// Same actor as UnkStruct_80114C1C (text_80114C1C.c)
struct UnkActor_80113B54 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x28 - 0x18];
    /* 0x028 */ f32 unk_0x28; // y of the position given to fn_801EF830
    /* 0x02C */ u8 unk_0x02C[0x274 - 0x2C];
    /* 0x274 */ s32 unk_0x274; // added to the sprite index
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
extern const char lbl_80464968[]; /* "enemy_both2_sob.bin" */
extern const char lbl_8046497C[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053C690; /* 1.0f */

void fn_801EF830(s32 layer, Vec3f* pos, UnkDrawParams* params, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80113B54(UnkActor_80113B54* self, s32 index);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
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

static inline void drawSob(s32 layer, Vec3f* pos, const char* sobName, s32 index, UnkDrawParams* params) {
    if (layer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', sobName);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, lbl_8053C690, lbl_8053C690, params);
    }
}

void fn_80113B54(UnkActor_80113B54* self, s32 index) {
    UnkDrawParams params;
    UnkDrawParams params2;
    Vec3f pos2;

    UnkDrawParams_init(&params);
    UnkDrawParams_init(&params2);
    Vec3f_copy(&pos2, &self->mPos);
    pos2.y = self->unk_0x28;

    if (index == 0x1D6) {
        fn_801EF830(self->mLayer, &pos2, &params2, 7, lbl_80464968, index + self->unk_0x274, 0);

        s32 sprite = index + self->unk_0x274;
        Vec3f* pos = &self->mPos;
        if (self->mLayer < 8) {
            void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80464968);
            fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, sprite, lbl_8053C690, lbl_8053C690, &params);
        }
    } else {
        fn_801EF830(self->mLayer, &pos2, &params2, 7, lbl_8046497C, index + self->unk_0x274, 0);

        s32 sprite = index + self->unk_0x274;
        Vec3f* pos = &self->mPos;
        if (self->mLayer < 8) {
            void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_8046497C);
            fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, sprite, lbl_8053C690, lbl_8053C690, &params);
        }
    }
}
