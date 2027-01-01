// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

class UnkStruct_804201E0 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08[4];
    /* 0x18 */ UnkObject* unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x2C - 0x1C];
    /* 0x2C */ UnkObject* unk_0x2C[4];
    /* 0x3C */ u8 unk_0x3C[0x4C - 0x3C];
    /* 0x4C */ UnkObject* unk_0x4C;
    /* 0x50 */ UnkObject* unk_0x50;
    /* 0x54 */ UnkObject* unk_0x54;
    /* 0x58 */ UnkObject* unk_0x58;
    /* 0x5C */ UnkObject* unk_0x5C;
    /* 0x60 */ u8 unk_0x60[0x6C - 0x60];
    /* 0x6C */ UnkObject* unk_0x6C;
    /* 0x70 */ UnkObject* unk_0x70;
    /* 0x74 */ UnkObject* unk_0x74[4];
    /* 0x84 */ UnkObject* unk_0x84[4];
    /* 0x94 */ UnkObject* unk_0x94[4];
    /* 0xA4 */ UnkObject* unk_0xA4[4];
    /* 0xB4 */ UnkObject* unk_0xB4[4];
    /* 0xC4 */ UnkObject* unk_0xC4[4];
    /* 0xD4 */ UnkObject* unk_0xD4[4];
    /* 0xE4 */ UnkObject* unk_0xE4[4];
};

extern "C" {
extern u8 lbl_804B13D4[]; /* UnkStruct_804201E0 vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_804201E0* fn_804201E0(UnkStruct_804201E0* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B13D4;
        if (self->unk_0x50 != NULL) {
            delete self->unk_0x50;
            self->unk_0x50 = 0;
        }
        delete self->unk_0x4C;
        self->unk_0x4C = 0;
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x08[i];
            self->unk_0x08[i] = 0;
            delete self->unk_0x2C[i];
            self->unk_0x2C[i] = 0;
        }
        delete self->unk_0x18;
        self->unk_0x18 = 0;
        delete self->unk_0x54;
        self->unk_0x54 = 0;
        delete self->unk_0x58;
        self->unk_0x58 = 0;
        delete self->unk_0x5C;
        self->unk_0x5C = 0;
        delete self->unk_0x6C;
        self->unk_0x6C = 0;
        delete self->unk_0x70;
        self->unk_0x70 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x74[i];
            self->unk_0x74[i] = 0;
            delete self->unk_0x84[i];
            self->unk_0x84[i] = 0;
            delete self->unk_0x94[i];
            self->unk_0x94[i] = 0;
            delete self->unk_0xA4[i];
            self->unk_0xA4[i] = 0;
            delete self->unk_0xB4[i];
            self->unk_0xB4[i] = 0;
            delete self->unk_0xC4[i];
            self->unk_0xC4[i] = 0;
            delete self->unk_0xD4[i];
            self->unk_0xD4[i] = 0;
            delete self->unk_0xE4[i];
            self->unk_0xE4[i] = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
