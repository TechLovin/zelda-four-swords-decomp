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

class UnkStruct_80444A24 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ UnkObject* unk_0x0C;
    /* 0x10 */ UnkObject* unk_0x10[6];
    /* 0x28 */ UnkObject* unk_0x28[2];
};

extern "C" {
extern u8 lbl_804B1B60[]; /* UnkStruct_80444A24 vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_80444A24* fn_80444A24(UnkStruct_80444A24* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1B60;
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        delete self->unk_0x0C;
        self->unk_0x0C = 0;
        for (s32 i = 0; i < 6; i++) {
            delete self->unk_0x10[i];
            self->unk_0x10[i] = 0;
        }
        for (s32 i = 0; i < 2; i++) {
            delete self->unk_0x28[i];
            self->unk_0x28[i] = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
