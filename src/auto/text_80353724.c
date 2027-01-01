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

struct UnkActor_80353724 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x23C - 0x18];
    /* 0x23C */ s32 unk_0x23C; // body frame
    /* 0x240 */ u8 unk_0x240[0x4];
    /* 0x244 */ s32 unk_0x244; // frame of the second sprite
    /* 0x248 */ s32 unk_0x248; // color
    /* 0x24C */ s32 unk_0x24C; // kind of the second sprite, 8: none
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
/* Constants of the actor's file (.rodata 0x80472240-0x80472288) */
extern const s32 lbl_80472240[8] = { 1, 5, 9, 13, 17, 21, 25, 29 }; // first frame by kind
extern const s32 lbl_80472260[4] = { 3, 4, 5, 4 };                  // body frames
extern const char lbl_80472270[] = "enemy_both2_sob.bin";

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80542720; /* 1.0f */

void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, UnkDrawParams* params);
void fn_80353724(UnkActor_80353724* self);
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

static inline void drawSob(UnkActor_80353724* self, Vec3f* pos, s32 index, UnkDrawParams* params) {
    if (self->mLayer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80472270);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, lbl_80542720, lbl_80542720, params);
    }
}

void fn_80353724(UnkActor_80353724* self) {
    Vec3f pos;
    UnkDrawParams params;

    Vec3f_copy(&pos, &self->mPos);
    UnkDrawParams_init(&params);
    params.unk_0x2D = 1;
    params.unk_0x1C = 2;
    params.unk_0x1D = 1;

    if (self->unk_0x24C < 8) {
        Vec3f topPos;

        Vec3f_copy(&topPos, &self->mPos);
        topPos.x -= 2.5f;
        switch (self->unk_0x24C) {
            case 2:
            case 3:
                topPos.y += 3.0f;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                topPos.y += 13.0f;
                break;
        }
        switch (self->unk_0x23C) {
            case 1:
            case 3:
                topPos.y += 1.5f;
                break;
            case 2:
                topPos.y += 2.5f;
                break;
        }
        drawSob(self, &topPos, self->unk_0x244 + lbl_80472240[self->unk_0x24C], &params);
    }

    switch (self->unk_0x248) {
        case 0:
            params.mPaletteMap.mEntries[2] = 2;
            break;
        case 1:
            params.mPaletteMap.mEntries[2] = 3;
            break;
        case 2:
            params.mPaletteMap.mEntries[2] = 4;
            break;
        case 3:
            params.mPaletteMap.mEntries[2] = 9;
            break;
    }
    drawSob(self, &self->mPos, lbl_80472260[self->unk_0x23C] + 0xC0, &params);
}
