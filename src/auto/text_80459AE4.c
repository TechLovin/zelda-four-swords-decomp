// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x96];
    /* 0x96 */ u8 unk_0x96;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AF80 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x06 */ u8 unk_0x06;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ void* unk_0x14;
    /* 0x18 */ void* unk_0x18[4];
    /* 0x28 */ void* unk_0x28;
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ void* unk_0x30;
    /* 0x34 */ void* unk_0x34;
    /* 0x38 */ void* unk_0x38;
    /* 0x3C */ void* unk_0x3C;
    /* 0x40 */ void* unk_0x40;
    /* 0x44 */ void* unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x4];
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ f32 unk_0x50;
    /* 0x54 */ f32 unk_0x54;
    /* 0x58 */ s32 unk_0x58;
    /* 0x5C */ s32 unk_0x5C;
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ s8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A;
    /* 0x6B */ u8 unk_0x6B;
    /* 0x6C */ u8 unk_0x6C;
    /* 0x6D */ u8 unk_0x6D;
    /* 0x70 */ s32 unk_0x70;
    /* 0x74 */ u8 unk_0x74;
    /* 0x75 */ u8 unk_0x75;
    /* 0x78 */ s32 unk_0x78;
    /* 0x7C */ u8 unk_0x7C;
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 unk_0x84;
} UnkStruct_8053AF80;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AF80* lbl_8053AF80;
extern GlobalObject lbl_804B21DC;
extern const f32 lbl_80543EB0;

extern void fn_800289FC(GlobalObject* object, s32 size, s32 count);

void fn_8045A080(UnkStruct_8053AF80* self) {
    self->unk_0x80 = 0;
    self->unk_0x84 = 0;
    lbl_8053AF80 = self;
    self->unk_0x30 = NULL;
    self->unk_0x34 = NULL;
    self->unk_0x38 = NULL;
    self->unk_0x00 = 0;
    self->unk_0x6B = 0;
    self->unk_0x70 = 0;
    self->unk_0x6C = 0;
    self->unk_0x6D = 0;
    self->unk_0x74 = 0;
    self->unk_0x04 = 0;
    self->unk_0x05 = 1;
    self->unk_0x06 = 0;
    self->unk_0x08 = lbl_80543EB0;
    self->unk_0x0C = lbl_80543EB0;
    self->unk_0x10 = lbl_80543EB0;
}

u8 fn_8045A0D8(void) {
    return lbl_8053AAF8->unk_0x96;
}

void fn_8045A0E4(s32 count) {
    fn_800289FC(&lbl_804B21DC, 0x40, count);
}

