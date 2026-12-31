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

struct UnkStruct_80440EE8 {
    /* 0x00 */ const void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8;
};

extern "C" {
extern const u8 lbl_804B1988[];          /* vtable */
extern UnkStruct_80440EE8* lbl_8053AED8; /* the current instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_80440EE8* fn_80440F30(UnkStruct_80440EE8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1988;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        delete self->unk_0x8;
        self->unk_0x8 = 0;
        lbl_8053AED8 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
