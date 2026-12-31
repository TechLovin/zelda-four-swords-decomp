// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

/* The object lbl_8053AF48 points to; it's larger than this (see text_8037ADD8.c) */
class UnkStruct_8053AF48 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ UnkObject* unk_0x0C;
    /* 0x10 */ UnkObject* unk_0x10[3];
};

extern "C" {
extern u8 lbl_804B1DA8[]; /* UnkStruct_8053AF48 vtable */
extern UnkStruct_8053AF48* lbl_8053AF48;
extern void* lbl_8053AF80;

void fn_80459274(void* self);
void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AF48* fn_80454CD8(UnkStruct_8053AF48* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804B1DA8;
        fn_80459274(lbl_8053AF80);
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        delete self->unk_0x0C;
        self->unk_0x0C = 0;
        for (i = 0; i < 3; i++) {
            delete self->unk_0x10[i];
            self->unk_0x10[i] = 0;
        }
        lbl_8053AF48 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
