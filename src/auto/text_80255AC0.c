// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Built by fn_8045B46C; derived from the sound object whose destructor is fn_8045787C. */
typedef struct UnkStruct_8045B46C {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ const void* unk_0x08; /* vtable */
    /* 0x0C */ u8 unk_0x0C[0xC];
    /* 0x18 */ const void* unk_0x18; /* second base's vtable */
    /* 0x1C */ u8 unk_0x1C[0x40];
    /* 0x5C */ u8 unk_0x5C;
} UnkStruct_8045B46C;

extern const u8 lbl_804B20F8[]; /* vtables: the second base's starts at 0x24 */

void* fn_8045787C(void* self, s16 shouldDelete); /* base class destructor */
void dtor_80084580(void* ptr);                   /* operator delete */

UnkStruct_8045B46C* fn_80255AC0(UnkStruct_8045B46C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->unk_0x08 = lbl_804B20F8;
        self->unk_0x18 = lbl_804B20F8 + 0x24;
        fn_8045787C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
