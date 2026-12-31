// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[3];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_803ED83C {
    /* 0x000 */ u8 unk_0x000[0x360];
    /* 0x360 */ s32 unk_0x360;
} UnkStruct_803ED83C;

typedef struct UnkStruct_803FC304 {
    /* 0x000 */ u8 unk_0x000[0x350];
    /* 0x350 */ s32 unk_0x350;
} UnkStruct_803FC304;

typedef struct UnkStruct_803A8600 {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ UnkStruct_803ED83C* unk_0x4;
    /* 0x8 */ UnkStruct_803FC304* unk_0x8;
    /* 0xC */ s32 unk_0xC;
} UnkStruct_803A8600;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_803ED83C(UnkStruct_803ED83C* self);
void fn_803FC304(UnkStruct_803FC304* self);

void fn_803A8600(UnkStruct_803A8600* self) {
    if (lbl_8053AAF8->unk_0x7F) {
        fn_803ED83C(self->unk_0x4);
        self->unk_0xC = self->unk_0x4->unk_0x360;
    } else {
        fn_803FC304(self->unk_0x8);
        self->unk_0xC = self->unk_0x8->unk_0x350;
    }
}
