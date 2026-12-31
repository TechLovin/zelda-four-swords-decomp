// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class OwnedObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~OwnedObject();
};

struct Manager8044368C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8;
    /* 0x0C */ OwnedObject* unk_0xC;
};

extern "C" {
extern u8 lbl_804B1AE8[];             /* vtable */
extern Manager8044368C* lbl_8053AEF0; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}

/* Destructor: deletes the three owned objects and clears the instance pointer. */
extern "C" Manager8044368C* fn_8044368C(Manager8044368C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1AE8;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        delete self->unk_0xC;
        self->unk_0xC = 0;
        lbl_8053AEF0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
