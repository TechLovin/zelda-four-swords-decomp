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

struct Manager804460AC {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OwnedObject* unk_0x4;
    /* 0x08 */ OwnedObject* unk_0x8[4];
    /* 0x18 */ OwnedObject* unk_0x18[4];
    /* 0x28 */ OwnedObject* unk_0x28[4];
    /* 0x38 */ u8 unk_0x38[4]; /* hundredths, see fn_801ED3DC */
    /* 0x3C */ u8 unk_0x3C[4]; /* seconds */
    /* 0x40 */ u8 unk_0x40[4];
    /* 0x44 */ u8 unk_0x44; /* bits 0-3: unk_0x38/unk_0x3C set, bits 4-7: unk_0x40 set */
};

extern "C" {
extern u8 lbl_804B1BB0[];             /* vtable */
extern Manager804460AC* lbl_8053AEF8; /* the only instance */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" Manager804460AC* fn_804460AC(Manager804460AC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1BB0;
        delete self->unk_0x4;
        self->unk_0x4 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x8[i];
            self->unk_0x8[i] = 0;
            delete self->unk_0x18[i];
            self->unk_0x18[i] = 0;
            delete self->unk_0x28[i];
            self->unk_0x28[i] = 0;
        }
        lbl_8053AEF8 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
