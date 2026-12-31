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

struct Manager80442368 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8;
    /* 0x0C */ OwnedObject* unk_0xC;
};

extern "C" {
extern u8 lbl_804B19F0[];             /* vtable */
extern Manager80442368* lbl_8053AEE0; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" Manager80442368* fn_80442368(Manager80442368* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B19F0;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        delete self->unk_0xC;
        self->unk_0xC = 0;
        lbl_8053AEE0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
