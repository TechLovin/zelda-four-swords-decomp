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

struct Owner80391974 {
    /* 0x00 */ const void* vtable;
    /* 0x04 */ u8 unk_0x4[0x44];
    /* 0x48 */ OwnedObject* unk_0x48;
    /* 0x4C */ OwnedObject* unk_0x4C;
};

extern "C" {
extern const u8 lbl_804AF490[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" Owner80391974* fn_80391974(Owner80391974* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF490;
        delete self->unk_0x48;
        self->unk_0x48 = 0;
        delete self->unk_0x4C;
        self->unk_0x4C = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
