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

struct Manager804484C8 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8[4];
    /* 0x18 */ OwnedObject* unk_0x18[4];
};

extern "C" {
extern u8 lbl_804B1C58[];             /* vtable */
extern Manager804484C8* lbl_8053AF10; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" Manager804484C8* fn_804484C8(Manager804484C8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1C58;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x8[i];
            self->unk_0x8[i] = 0;
            delete self->unk_0x18[i];
            self->unk_0x18[i] = 0;
        }
        lbl_8053AF10 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
