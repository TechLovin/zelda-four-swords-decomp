// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_804007C4_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_804007C4_Member();
};

class UnkClass_80529DEC_0x18 {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_80529DEC_0x18();
    /* 0x0C */ virtual void func_0xC();
};

/* The object lbl_8053AAF0 points at, constructed by fn_804009CC */
class UnkClass_804009CC {
public:
    /* 0x00 */ void** mVtable;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ UnkClass_804007C4_Member* unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ UnkClass_804007C4_Member* unk_0x14;
    /* 0x18 */ UnkClass_804007C4_Member* unk_0x18;
    /* 0x1C */ UnkClass_804007C4_Member* unk_0x1C;
    /* 0x20 */ UnkClass_804007C4_Member* unk_0x20;
    /* 0x24 */ UnkClass_804007C4_Member* unk_0x24;
    /* 0x28 */ UnkClass_804007C4_Member* unk_0x28;
    /* 0x2C */ UnkClass_804007C4_Member* unk_0x2C;
    /* 0x30 */ UnkClass_804007C4_Member* unk_0x30;
    /* the rest is in text_804009CC.c */
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x18];
    /* 0x018 */ UnkClass_80529DEC_0x18* unk_0x018;
    /* 0x01C */ u8 unk_0x01C[0x225 - 0x1C];
    /* 0x225 */ u8 unk_0x225;
    /* 0x226 */ u8 unk_0x226[0x354 - 0x226];
}; // size 0x354

extern "C" {
extern void* lbl_804B0F50[]; /* UnkClass_804009CC vtable */
extern UnkStruct_80529DEC lbl_80529DEC;

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_804009CC* fn_804007C4(UnkClass_804009CC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mVtable = lbl_804B0F50;
        lbl_80529DEC.unk_0x018->func_0xC();
        delete self->unk_0x0C;
        self->unk_0x0C = 0;
        delete self->unk_0x14;
        self->unk_0x14 = 0;
        if (self->unk_0x18 != 0) {
            delete self->unk_0x18;
            self->unk_0x18 = 0;
        }
        if (self->unk_0x1C != 0) {
            delete self->unk_0x1C;
            self->unk_0x1C = 0;
        }
        if (self->unk_0x20 != 0) {
            delete self->unk_0x20;
            self->unk_0x20 = 0;
        }
        if (self->unk_0x24 != 0) {
            delete self->unk_0x24;
            self->unk_0x24 = 0;
        }
        if (self->unk_0x28 != 0) {
            delete self->unk_0x28;
            self->unk_0x28 = 0;
        }
        if (self->unk_0x2C != 0) {
            delete self->unk_0x2C;
            self->unk_0x2C = 0;
        }
        if (self->unk_0x30 != 0) {
            delete self->unk_0x30;
            self->unk_0x30 = 0;
        }
        lbl_80529DEC.unk_0x225 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
