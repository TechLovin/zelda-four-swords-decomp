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

struct Manager80431C38 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8;
    /* 0x0C */ OwnedObject* unk_0xC;
    /* 0x10 */ OwnedObject* unk_0x10[5];
    /* 0x24 */ OwnedObject* unk_0x24[5];
};

extern "C" {
extern u8 lbl_804B1634[];             /* vtable */
extern Manager80431C38* lbl_8053AEC0; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" Manager80431C38* fn_80431C38(Manager80431C38* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1634;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        delete self->unk_0xC;
        self->unk_0xC = 0;
        for (s32 i = 0; i < 5; i++) {
            delete self->unk_0x10[i];
            self->unk_0x10[i] = 0;
            delete self->unk_0x24[i];
            self->unk_0x24[i] = 0;
        }
        lbl_8053AEC0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
