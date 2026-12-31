// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class UnkMember_80119E5C {
public:
    virtual ~UnkMember_80119E5C();
};

struct UnkStruct_80119E5C {
    /* 0x00 */ u8 unk_0x0[0x2C];
    /* 0x2C */ UnkMember_80119E5C* unk_0x2C;
};

extern "C" void dtor_80084580(void* ptr);

/* destructor */
extern "C" UnkStruct_80119E5C* fn_80119E5C(UnkStruct_80119E5C* self, s16 shouldDelete) {
    if (self != 0) {
        if (self->unk_0x2C != 0) {
            delete self->unk_0x2C;
        }
        self->unk_0x2C = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus reset
