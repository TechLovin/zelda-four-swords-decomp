// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class J2DPicture {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DPicture();
};

struct UnkStruct_8042EB14;

/* The object lbl_8053AE00 points to; it's larger than this (see text_804170B0.c) */
struct UnkStruct_8053AE00 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x20];
    /* 0x24 */ J2DPicture* unk_0x24; /* the members' class is a guess: only their virtual destructor is known */
    /* 0x28 */ J2DPicture* unk_0x28[3];
    /* 0x34 */ J2DPicture* unk_0x34;
    /* 0x38 */ J2DPicture* unk_0x38;
    /* 0x3C */ J2DPicture* unk_0x3C[10];
    /* 0x64 */ u8 unk_0x64[0x8];
    /* 0x6C */ J2DPicture* unk_0x6C[10];
    /* 0x94 */ u8 unk_0x94[0x8];
    /* 0x9C */ J2DPicture* unk_0x9C;
    /* 0xA0 */ u8 unk_0xA0[0x4];
    /* 0xA4 */ J2DPicture* unk_0xA4[15];
    /* 0xE0 */ s32 unk_0xE0;
};

extern "C" {
extern u8 lbl_804B1378[]; /* UnkStruct_8053AE00 vtable */
extern UnkStruct_8053AE00* lbl_8053AE00;
extern UnkStruct_8042EB14* lbl_8053AEC4;

void fn_8042EB14(UnkStruct_8042EB14* self);
void dtor_80084580(void* ptr); /* operator delete */
}

extern "C" UnkStruct_8053AE00* fn_8041769C(UnkStruct_8053AE00* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1378;
        fn_8042EB14(lbl_8053AEC4);
        delete self->unk_0x24;
        self->unk_0x24 = 0;
        for (s32 i = 0; i < 3; i++) {
            delete self->unk_0x28[i];
            self->unk_0x28[i] = 0;
        }
        delete self->unk_0x34;
        self->unk_0x34 = 0;
        delete self->unk_0x38;
        self->unk_0x38 = 0;
        for (s32 i = 0; i < 10; i++) {
            delete self->unk_0x3C[i];
            self->unk_0x3C[i] = 0;
            delete self->unk_0x6C[i];
            self->unk_0x6C[i] = 0;
        }
        delete self->unk_0x9C;
        self->unk_0x9C = 0;
        for (s32 i = 0; i < 15; i++) {
            delete self->unk_0xA4[i];
            self->unk_0xA4[i] = 0;
        }
        lbl_8053AE00 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
