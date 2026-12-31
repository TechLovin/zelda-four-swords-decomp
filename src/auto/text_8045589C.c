// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

class UnkMember_8045589C {
public:
    virtual ~UnkMember_8045589C();
};

struct UnkClass_8045589C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkMember_8045589C* unk_0x4[11];
};

extern "C" void* lbl_804B1E1C[]; /* vtable */
extern "C" UnkClass_8045589C* lbl_8053AF50;
extern "C" void dtor_80084580(void* ptr); /* operator delete */

extern "C" UnkClass_8045589C* fn_8045589C(UnkClass_8045589C* self, s16 shouldDelete) {
    if (self != 0) {
        self->vtable = lbl_804B1E1C;
        for (s32 i = 0; i < 11; i++) {
            delete self->unk_0x4[i];
            self->unk_0x4[i] = 0;
        }
        lbl_8053AF50 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
