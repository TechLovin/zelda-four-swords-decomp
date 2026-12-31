// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Rectf {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rectf;

typedef struct UnkStruct_80241B44 {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 unk_0x3B4;
    /* 0x3B8 */ u8 unk_0x3B8[0x834];
    /* 0xBEC */ void* unk_0xBEC;
} UnkStruct_80241B44;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x164];
    /* 0x164 */ Rectf unk_0x164;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8030AE84(void* self, Rectf* rect);

void fn_80241B44(UnkStruct_80241B44* self, Rectf* rect) {
    if (self->unk_0x3B4 < 8) {
        UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;

        rect->left = camera->unk_0x164.left;
        rect->top = camera->unk_0x164.top;
        rect->right = camera->unk_0x164.right;
        rect->bottom = camera->unk_0x164.bottom;
    } else {
        fn_8030AE84(self->unk_0xBEC, rect);
    }
}
