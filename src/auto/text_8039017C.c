// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_8039017C_Member {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8039017C_Member();
};

class UnkClass_80529DEC_0x34 {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_80529DEC_0x34();
    /* 0x0C */ virtual void func_0xC();
};

/* The object lbl_8053AD80 points at (see fn_8039003C) */
class UnkStruct_8053AD80 {
public:
    /* 0x0 */ void* vtable;
    /* 0x4 */ UnkClass_8039017C_Member* unk_0x4;
    /* 0x8 */ UnkClass_8039017C_Member* unk_0x8;
};

struct JKRHeap;

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x00[0x8];
    /* 0x008 */ JKRHeap* unk_0x08;
    /* 0x00C */ u8 unk_0x0C[0x28];
    /* 0x034 */ UnkClass_80529DEC_0x34* unk_0x34;
    /* 0x038 */ u8 unk_0x38[0xC0];
    /* 0x0F8 */ s32 unk_0xF8;
    /* 0x0FC */ s32 unk_0xFC;
    /* 0x100 */ s32 unk_0x100;
    /* 0x104 */ s32 unk_0x104;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804AF480[]; /* UnkStruct_8053AD80 vtable */
extern UnkStruct_8053AD80* lbl_8053AD80;

void dtor_80084580(void* ptr);    /* operator delete */
s32 fn_80083A68(JKRHeap* heap);   /* JKRHeap::getTotalFreeSize */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AD80* fn_8039017C(UnkStruct_8053AD80* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF480;
        fn_80083A68(lbl_80529DEC.unk_0x08);
        lbl_80529DEC.unk_0xF8 = 0;
        lbl_80529DEC.unk_0xFC = 0;
        lbl_80529DEC.unk_0x100 = 0;
        lbl_80529DEC.unk_0x104 = 0;
        if (self->unk_0x4 != NULL) {
            delete self->unk_0x4;
            self->unk_0x4 = 0;
        }
        if (self->unk_0x8 != NULL) {
            delete self->unk_0x8;
            self->unk_0x8 = 0;
        }
        lbl_80529DEC.unk_0x34->func_0xC();
        lbl_8053AD80 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
