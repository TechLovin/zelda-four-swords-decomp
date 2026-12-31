// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkMember_803DA878 {
public:
    virtual ~UnkMember_803DA878();
};

struct UnkStruct_8053ADC8 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkMember_803DA878* unk_0x4;
    u8 pad_0x8[0x20 - 0x8];
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
};

extern "C" void* lbl_804B04F8[];                 /* vtable */
extern "C" UnkStruct_8053ADC8* lbl_8053ADC8;     /* the only instance */
extern "C" void dtor_80084580(void* ptr);        /* operator delete */

extern "C" UnkStruct_8053ADC8* fn_803DA878(UnkStruct_8053ADC8* self, s16 shouldDelete) {
    if (self != 0) {
        self->vtable = lbl_804B04F8;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        lbl_8053ADC8 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
