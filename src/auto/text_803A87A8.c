// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_803A87A8_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_803A87A8_Member();
};

class UnkClass_80529DEC_0x28 {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_80529DEC_0x28();
    /* 0x0C */ virtual void func_0xC();
};

/* The object lbl_8053AD98 points at (see fn_803A85E4) */
class UnkStruct_8053AD98 {
public:
    /* 0x0 */ void* vtable;
    /* 0x4 */ UnkClass_803A87A8_Member* unk_0x4;
    /* 0x8 */ UnkClass_803A87A8_Member* unk_0x8;
    /* 0xC */ s32 unk_0xC;
};

struct JKRHeap;

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x1C];
    /* 0x28 */ UnkClass_80529DEC_0x28* unk_0x28;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804AF878[]; /* UnkStruct_8053AD98 vtable */
extern UnkStruct_8053AD98* lbl_8053AD98;

void dtor_80084580(void* ptr);    /* operator delete */
s32 fn_80083A68(JKRHeap* heap);   /* JKRHeap::getTotalFreeSize */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AD98* fn_803A87A8(UnkStruct_8053AD98* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF878;
        fn_80083A68(lbl_80529DEC.unk_0x08);
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        lbl_80529DEC.unk_0x28->func_0xC();
        lbl_8053AD98 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
