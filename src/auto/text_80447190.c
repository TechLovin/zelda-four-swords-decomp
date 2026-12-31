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

struct Manager80447190 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8[4];
    /* 0x18 */ OwnedObject* unk_0x18[4];
};

extern "C" {
extern u8 lbl_804B1BE8[];             /* vtable */
extern Manager80447190* lbl_8053AF00; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}

/* Destructor: deletes the owned objects and clears the instance pointer. */
extern "C" Manager80447190* fn_80447190(Manager80447190* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1BE8;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x8[i];
            self->unk_0x8[i] = 0;
            delete self->unk_0x18[i];
            self->unk_0x18[i] = 0;
        }
        lbl_8053AF00 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
