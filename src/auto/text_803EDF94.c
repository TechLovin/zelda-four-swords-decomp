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

/* Class with its vtable pointer at 0x08 and its destructor at vtable offset 0x30 */
class UnkObject2 {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual ~UnkObject2();
};

class UnkStruct_803EDF94 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ UnkObject* unk_0x0C;
    /* 0x10 */ UnkObject* unk_0x10;
    /* 0x14 */ UnkObject* unk_0x14;
    /* 0x18 */ UnkObject* unk_0x18[4];
    /* 0x28 */ UnkObject* unk_0x28[4];
    /* 0x38 */ UnkObject* unk_0x38[4];
    /* 0x48 */ UnkObject* unk_0x48[4];
    /* 0x58 */ u8 unk_0x58[4];
    /* 0x5C */ UnkObject* unk_0x5C;
    /* 0x60 */ UnkObject* unk_0x60;
    /* 0x64 */ UnkObject* unk_0x64;
    /* 0x68 */ UnkObject* unk_0x68[4];
    /* 0x78 */ u8 unk_0x78[4];
    /* 0x7C */ UnkObject2* unk_0x7C[4];
};

extern "C" {
extern u8 lbl_804B0B00[]; /* UnkStruct_803EDF94 vtable */

void dtor_80084580(void* ptr); /* operator delete */
}

extern "C" UnkStruct_803EDF94* fn_803EDF94(UnkStruct_803EDF94* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B0B00;
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        delete self->unk_0x0C;
        self->unk_0x0C = 0;
        delete self->unk_0x10;
        self->unk_0x10 = 0;
        delete self->unk_0x14;
        self->unk_0x14 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x18[i];
            self->unk_0x18[i] = 0;
            delete self->unk_0x38[i];
            self->unk_0x38[i] = 0;
            delete self->unk_0x28[i];
            self->unk_0x28[i] = 0;
            delete self->unk_0x48[i];
            self->unk_0x48[i] = 0;
        }
        delete self->unk_0x64;
        self->unk_0x64 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x68[i];
            self->unk_0x68[i] = 0;
        }
        delete self->unk_0x5C;
        self->unk_0x5C = 0;
        delete self->unk_0x60;
        self->unk_0x60 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x7C[i];
            self->unk_0x7C[i] = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
