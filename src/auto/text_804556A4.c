// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10 UnkStruct_8053AB10;
typedef struct UnkPicture UnkPicture;

typedef struct UnkColor {
    /* 0x0 */ u32 rgba;
} UnkColor;

typedef struct UnkPictureVtable {
    /* 0x000 */ u8 unk_0x000[0xEC];
    /* 0x0EC */ void (*draw)(UnkPicture* self, f32 x, f32 y, f32 width, f32 height, u8 mirrorX, u8 mirrorY, u8 rotate);
    /* 0x0F0 */ u8 unk_0x0F0[0x12C - 0xF0];
    /* 0x12C */ void (*setColor)(UnkPicture* self, UnkColor color);
} UnkPictureVtable;

struct UnkPicture {
    /* 0x00 */ UnkPictureVtable* vtable;
};

/* Same class as in text_8045560C.c */
typedef struct UnkEntry_8045560C {
    /* 0x00 */ f32 mX;
    /* 0x04 */ f32 mY;
    /* 0x08 */ f32 mScale;
    /* 0x0C */ UnkColor mColor;
    /* 0x10 */ u8 mPictureIndex;
    /* 0x11 */ u8 mActive;
} UnkEntry_8045560C; // size 0x14

typedef struct UnkClass_8045560C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkPicture* mPictures[11];
    /* 0x30 */ UnkEntry_8045560C mEntries[128];
} UnkClass_8045560C;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8013B490(UnkStruct_8053AB10*);
