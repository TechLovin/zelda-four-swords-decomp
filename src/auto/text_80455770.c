// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
}; // size 0x4

/* JUtility::TColor */
struct JUTColor : public GXColor {
    void set(u8 red, u8 green, u8 blue, u8 alpha) {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }
}; // size 0x4

struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x858];
    /* 0x858 */ f32 unk_0x858;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80543E60; /* 48.0f */
extern const f32 lbl_80543E64; /* 0.5f */

void fn_8030C5F0(void* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);
}

struct UnkEntry_80455770 {
    /* 0x00 */ f32 mPosX;
    /* 0x04 */ f32 mPosY;
    /* 0x08 */ f32 mSize;
    /* 0x0C */ JUTColor mColor;
    /* 0x10 */ u8 mType;
    /* 0x11 */ bool mActive;
}; // size 0x14

struct UnkClass_80455770 {
    void setEntry(int i, bool active, u8 type, const Vec3f& pos, f32 size, JUTColor color) {
        JUTColor* entryColor = &mEntries[i].mColor;

        mEntries[i].mActive = active;
        mEntries[i].mType = type;
        mEntries[i].mSize = size;
        mEntries[i].mPosX = pos.x - mEntries[i].mSize * lbl_80543E64;
        mEntries[i].mPosY = pos.y - mEntries[i].mSize * lbl_80543E64;
        entryColor->set(color.r, color.g, color.b, color.a);
    }

    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkEntry_80455770 mEntries[128];
};

extern "C" void fn_80455770(UnkClass_80455770* self, u8 type, const Vec3f* pos, JUTColor color, f32 scale) {
    Vec3f screenPos;
    f32 size = lbl_80543E60 * lbl_8053AB10->unk_0x24->unk_0x858;
    int i;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos, 0, 0, &screenPos);
    for (i = 0; i < 128; i++) {
        if (!self->mEntries[i].mActive) {
            JUTColor newColor;
            JUTColor* entryColor = &self->mEntries[i].mColor;

            newColor = color;
            self->mEntries[i].mActive = true;
            self->mEntries[i].mType = type;
            self->mEntries[i].mSize = scale * size;
            self->mEntries[i].mPosX = screenPos.x - self->mEntries[i].mSize * lbl_80543E64;
            self->mEntries[i].mPosY = screenPos.y - self->mEntries[i].mSize * lbl_80543E64;
            entryColor->set(newColor.r, newColor.g, newColor.b, newColor.a);
            return;
        }
    }
}
