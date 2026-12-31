// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_803D66A8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x8];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
} UnkStruct_803D66A8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AF80;

void fn_80458880(void* self, u32 arg1, s8 arg2);

#pragma exceptions on

void fn_803D66A8(UnkStruct_803D66A8* self) {
    UnkStruct_8053AB10_24* camera;

    self->unk_0x23C--;
    camera = lbl_8053AB10->unk_0x24;
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = -1;
        camera->unk_0x7F6 = 0;
    }
    if (self->unk_0x23C <= 0) {
        self->unk_0x240 = 4;
        self->unk_0x23C = 130;
        self->unk_0x230 = 5;
        fn_80458880(lbl_8053AF80, 45, -1);
    }
}
