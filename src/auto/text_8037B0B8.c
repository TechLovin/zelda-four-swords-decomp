// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on
class UnkClass_80452A80;
class UnkClass_80454DEC;

extern "C" {
extern void* lbl_804AE9B0[]; /* UnkClass_8037B0B8 vtable */

void* fn_80084370(u32 size);   /* operator new */
void dtor_80084580(void* ptr); /* operator delete */
void fn_80452A80(UnkClass_80452A80* self);
void fn_80454DEC(UnkClass_80454DEC* self);
}

class UnkClass_80452A80 {
public:
    UnkClass_80452A80() { fn_80452A80(this); }

    /* 0x000 */ u8 unk_0x000[0x188];
}; // size 0x188

class UnkClass_80454DEC {
public:
    UnkClass_80454DEC() { fn_80454DEC(this); }

    void* operator new(u32 size) { return fn_80084370(size); }
    void operator delete(void* ptr) { dtor_80084580(ptr); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

class UnkClass_8037B0B8 {
public:
    /* 0x0 */ void** mVtable;
    /* 0x4 */ UnkClass_80452A80* unk_0x4;
    /* 0x8 */ UnkClass_80454DEC* unk_0x8;
    /* 0xC */ u8 unk_0xC;
}; // size 0x10

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

extern "C" UnkStruct_8053AAF8* lbl_8053AAF8;
extern "C" UnkClass_8037B0B8* lbl_8053AD70;
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_8037B0B8* fn_8037B0B8(UnkClass_8037B0B8* self) {
    self->mVtable = lbl_804AE9B0;
    lbl_8053AD70 = self;
    self->unk_0x4 = 0;
    self->unk_0x8 = 0;
    self->unk_0xC = 0;

    if (lbl_8053AAF8->unk_0x7F) {
        self->unk_0x4 = new UnkClass_80452A80();
    } else {
        self->unk_0x8 = new UnkClass_80454DEC();
    }
    return self;
}
#pragma cplusplus reset
