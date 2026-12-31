// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkSubStruct_80390B64 {
    /* 0x00 */ u8 unk_0x00[0xB8];
    /* 0xB8 */ f32 mWidth;
    /* 0xBC */ f32 mHeight;
} UnkSubStruct_80390B64;

typedef struct UnkStruct_80390B64 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ u8 mState;
    /* 0x25 */ u8 unk_0x25[0x28 - 0x25];
    /* 0x28 */ u16 unk_0x28; // flags
    /* 0x2A */ u8 unk_0x2A[0x48 - 0x2A];
    /* 0x48 */ UnkSubStruct_80390B64* unk_0x48;
} UnkStruct_80390B64;

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ UnkStruct_80390B64* unk_0x114[4];
    /* 0x124 */ Vec3f unk_0x124[4]; // center positions
} UnkStruct_8053AD78;

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x38];
    /* 0x38 */ f32 unk_0x38;
} UnkStruct_8050DB0C;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkStruct_8050DB0C lbl_8050DB0C;
extern UnkStruct_8053AD78* lbl_8053AD78;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_805430BC; /* 0.5f */
extern const f32 lbl_805430C4;

#pragma cplusplus on
extern "C" void fn_8043DF8C(UnkClass_8053AED0* self, f32 x, f32 y);

static inline f32 getScale(const UnkStruct_80390B64* entry) {
    f32 scale = lbl_805430C4;

    if ((entry->unk_0x28 >> 6) & 1) {
        scale = lbl_8050DB0C.unk_0x38;
    }
    return scale;
}

static inline UnkStruct_80390B64* getEntry(s32 index) {
    return lbl_8053AD78->unk_0x114[index];
}

static inline void getSize(s32 index, f32& width, f32& height) {
    f32 scale = lbl_805430C4;

    if ((getEntry(index)->unk_0x28 >> 6) & 1) {
        scale = lbl_8050DB0C.unk_0x38;
    }
    width = scale * getEntry(index)->unk_0x48->mWidth;
    height = scale * getEntry(index)->unk_0x48->mHeight;
}

static inline f32 getCenterX(s32 index) {
    return lbl_8053AD78->unk_0x124[index].x;
}

static inline f32 getCenterY(s32 index) {
    return lbl_8053AD78->unk_0x124[index].y;
}

static inline void getCenter(s32 index, f32& x, f32& y) {
    x = lbl_8053AD78->unk_0x124[index].x;
    y = lbl_8053AD78->unk_0x124[index].y;
}

static inline void checkBox2(s32 index, f32 width, f32 height) {
    f32 x;
    f32 y;
    f32 halfWidth = lbl_805430BC * width;
    f32 halfHeight = lbl_805430BC * height;

    getCenter(index, x, y);
    fn_8043DF8C(lbl_8053AED0, x - halfWidth, y - halfHeight);
    getCenter(index, x, y);
    fn_8043DF8C(lbl_8053AED0, x + halfWidth, y - halfHeight);
    getCenter(index, x, y);
    fn_8043DF8C(lbl_8053AED0, x - halfWidth, y + halfHeight);
    getCenter(index, x, y);
    fn_8043DF8C(lbl_8053AED0, x + halfWidth, y + halfHeight);
}

static inline void checkBox(s32 index, f32 width, f32 height) {
    f32 halfWidth = lbl_805430BC * width;
    f32 halfHeight = lbl_805430BC * height;

    fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x - halfWidth, lbl_8053AD78->unk_0x124[index].y - halfHeight);
    fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x + halfWidth, lbl_8053AD78->unk_0x124[index].y - halfHeight);
    fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x - halfWidth, lbl_8053AD78->unk_0x124[index].y + halfHeight);
    fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x + halfWidth, lbl_8053AD78->unk_0x124[index].y + halfHeight);
}

static inline void checkEntry(s32 index) {
    UnkStruct_80390B64* entry = lbl_8053AD78->unk_0x114[index];
    f32 scale = lbl_805430C4;

    if ((entry->unk_0x28 >> 6) & 1) {
        scale = lbl_8050DB0C.unk_0x38;
    }
    f32 width = scale * entry->unk_0x48->mWidth;
    f32 height = scale * entry->unk_0x48->mHeight;
    if (entry->mState != 0) {
        checkBox(index, width, height);
    }
}

static inline void checkCorners(s32 index) {
    UnkStruct_80390B64* entry = lbl_8053AD78->unk_0x114[index];
    f32 scale = getScale(entry);
    f32 width = scale * entry->unk_0x48->mWidth;
    f32 height = scale * entry->unk_0x48->mHeight;

    if (entry->mState != 0) {
        f32 halfWidth = lbl_805430BC * width;
        f32 halfHeight = lbl_805430BC * height;

        fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x - halfWidth, lbl_8053AD78->unk_0x124[index].y - halfHeight);
        fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x + halfWidth, lbl_8053AD78->unk_0x124[index].y - halfHeight);
        fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x - halfWidth, lbl_8053AD78->unk_0x124[index].y + halfHeight);
        fn_8043DF8C(lbl_8053AED0, lbl_8053AD78->unk_0x124[index].x + halfWidth, lbl_8053AD78->unk_0x124[index].y + halfHeight);
    }
}

extern "C" void fn_8037EB4C(void) {
    for (int i = 0; i < 4; i++) {
        f32 width;
        f32 height;

        getSize(i, width, height);
        if (getEntry(i)->mState != 0) {
            checkBox2(i, lbl_805430BC * width, lbl_805430BC * height);
        }
    }
}
