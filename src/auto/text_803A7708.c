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

struct JKRHeap;

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
}; /* only the start is known */

/* The object lbl_8053AD90 points to; it's larger than this (see text_803A65EC.c) */
struct UnkStruct_8053AD90 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DPicture* unk_0x04; /* the members' class is a guess: only their virtual destructor is known */
    /* 0x08 */ J2DPicture* unk_0x08;
    /* 0x0C */ J2DPicture* unk_0x0C[6];
    /* 0x24 */ J2DPicture* unk_0x24;
    /* 0x28 */ J2DPicture* unk_0x28;
    /* 0x2C */ J2DPicture* unk_0x2C;
    /* 0x30 */ J2DPicture* unk_0x30;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804AF860[]; /* UnkStruct_8053AD90 vtable */
extern UnkStruct_8053AD90* lbl_8053AD90;

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AD90* fn_803A7708(UnkStruct_8053AD90* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF860;
        fn_80083A68(lbl_80529DEC.unk_0x08);
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        for (s32 i = 0; i < 6; i++) {
            delete self->unk_0x0C[i];
            self->unk_0x0C[i] = 0;
        }
        delete self->unk_0x24;
        self->unk_0x24 = 0;
        delete self->unk_0x28;
        self->unk_0x28 = 0;
        delete self->unk_0x2C;
        self->unk_0x2C = 0;
        delete self->unk_0x30;
        self->unk_0x30 = 0;
        lbl_8053AD90 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
