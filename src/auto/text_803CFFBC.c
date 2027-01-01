// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class JKRHeap;

/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
    /* 0x0C */ virtual void unkVirtual_0x0C();
};

class UnkStruct_803CFFBC {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[4];
    /* 0x10 */ UnkObject* unk_0x10;
    /* 0x14 */ UnkObject* unk_0x14;
    /* 0x18 */ UnkObject* unk_0x18;
    /* 0x1C */ UnkObject* unk_0x1C;
    /* 0x20 */ UnkObject* unk_0x20;
    /* 0x24 */ UnkObject* unk_0x24[4];
    /* 0x34 */ UnkObject* unk_0x34;
    /* 0x38 */ UnkObject* unk_0x38[3];
    /* 0x44 */ UnkObject* unk_0x44[3];
    /* 0x50 */ UnkObject* unk_0x50;
    /* 0x54 */ UnkObject* unk_0x54;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[8];
    /* 0x008 */ JKRHeap* unk_0x008;
    /* 0x00C */ u8 unk_0x00C[0x24];
    /* 0x030 */ UnkObject* unk_0x030;
    /* 0x034 */ u8 unk_0x034[0x320];
}; // size 0x354

extern "C" {
extern u8 lbl_804AFF60[]; /* UnkStruct_803CFFBC vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_803CFFBC* lbl_8053ADB0;

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr);  /* operator delete */
}

extern "C" UnkStruct_803CFFBC* fn_803CFFBC(UnkStruct_803CFFBC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AFF60;
        fn_80083A68(lbl_80529DEC.unk_0x008);
        delete self->unk_0x04;
        delete self->unk_0x08;
        delete self->unk_0x10;
        self->unk_0x10 = 0;
        delete self->unk_0x14;
        self->unk_0x14 = 0;
        delete self->unk_0x18;
        self->unk_0x18 = 0;
        delete self->unk_0x1C;
        self->unk_0x1C = 0;
        delete self->unk_0x20;
        self->unk_0x20 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x24[i];
            self->unk_0x24[i] = 0;
        }
        delete self->unk_0x34;
        self->unk_0x34 = 0;
        for (s32 i = 0; i < 3; i++) {
            delete self->unk_0x38[i];
            self->unk_0x38[i] = 0;
            delete self->unk_0x44[i];
            self->unk_0x44[i] = 0;
        }
        delete self->unk_0x50;
        self->unk_0x50 = 0;
        delete self->unk_0x54;
        self->unk_0x54 = 0;
        lbl_80529DEC.unk_0x030->unkVirtual_0x0C();
        lbl_8053ADB0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
