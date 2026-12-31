// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x858];
    /* 0x858 */ f32 unk_0x858;
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkEntry_80455770 {
    /* 0x00 */ f32 mPosX;
    /* 0x04 */ f32 mPosY;
    /* 0x08 */ f32 mSize;
    /* 0x0C */ GXColor mColor;
    /* 0x10 */ u8 mType;
    /* 0x11 */ u8 mActive;
} UnkEntry_80455770; // size 0x14

typedef struct UnkClass_80455770 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkEntry_80455770 mEntries[128];
} UnkClass_80455770;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543E60; /* 48.0f */
extern const f32 lbl_80543E64; /* 0.5f */

void fn_8030C5F0(void* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);

static inline void setColor(GXColor* color, u8 r, u8 g, u8 b, u8 a) {
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
}

static inline void setEntry(UnkClass_80455770* self, int i, u8 type, const Vec3f* pos, f32 size, GXColor color) {
    self->mEntries[i].mActive = 1;
    self->mEntries[i].mType = type;
    self->mEntries[i].mSize = size;
    self->mEntries[i].mPosX = pos->x - self->mEntries[i].mSize * lbl_80543E64;
    self->mEntries[i].mPosY = pos->y - self->mEntries[i].mSize * lbl_80543E64;
    self->mEntries[i].mColor = color;
}

void fn_80455770(UnkClass_80455770* self, u8 type, const Vec3f* pos, const GXColor* color, f32 scale) {
    Vec3f screenPos;
    f32 size = lbl_80543E60 * lbl_8053AB10->unk_0x24->unk_0x858;
    int i;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos, 0, 0, &screenPos);
    for (i = 0; i < 128; i++) {
        if (self->mEntries[i].mActive == 0) {
            GXColor entryColor = *color;

            self->mEntries[i].mActive = 1;
            self->mEntries[i].mType = type;
            self->mEntries[i].mSize = scale * size;
            self->mEntries[i].mPosX = screenPos.x - self->mEntries[i].mSize * lbl_80543E64;
            self->mEntries[i].mPosY = screenPos.y - self->mEntries[i].mSize * lbl_80543E64;
            setColor(&self->mEntries[i].mColor, entryColor.r, entryColor.g, entryColor.b, entryColor.a);
            break;
        }
    }
}
