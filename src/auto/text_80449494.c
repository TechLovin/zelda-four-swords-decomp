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

struct Manager80449494 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8;
    /* 0x0C */ OwnedObject* unk_0xC[4];
    /* 0x1C */ OwnedObject* unk_0x1C[4];
};

extern "C" {
extern u8 lbl_804B1C90[];             /* vtable */
extern Manager80449494* lbl_8053AF18; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" Manager80449494* fn_80449494(Manager80449494* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1C90;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0xC[i];
            self->unk_0xC[i] = 0;
            delete self->unk_0x1C[i];
            self->unk_0x1C[i] = 0;
        }
        lbl_8053AF18 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
