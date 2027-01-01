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

class UnkStruct_80426AD4 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08[4];
    /* 0x18 */ UnkObject* unk_0x18;
    /* 0x1C */ u8 unk_0x1C[0x2C - 0x1C];
    /* 0x2C */ UnkObject* unk_0x2C[4];
    /* 0x3C */ u8 unk_0x3C[0x4C - 0x3C];
    /* 0x4C */ UnkObject* unk_0x4C;
    /* 0x50 */ UnkObject* unk_0x50[4];
    /* 0x60 */ UnkObject* unk_0x60[4];
    /* 0x70 */ UnkObject* unk_0x70[4];
    /* 0x80 */ UnkObject* unk_0x80[4];
    /* 0x90 */ UnkObject* unk_0x90[4];
    /* 0xA0 */ UnkObject* unk_0xA0[4];
    /* 0xB0 */ UnkObject* unk_0xB0[4];
    /* 0xC0 */ UnkObject* unk_0xC0[4];
    /* 0xD0 */ UnkObject* unk_0xD0[4];
    /* 0xE0 */ UnkObject* unk_0xE0[4];
    /* 0xF0 */ UnkObject* unk_0xF0;
};

extern "C" {
extern u8 lbl_804B146C[]; /* UnkStruct_80426AD4 vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_80426AD4* fn_80426AD4(UnkStruct_80426AD4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B146C;
        delete self->unk_0x4C;
        self->unk_0x4C = 0;
        delete self->unk_0xF0;
        self->unk_0xF0 = 0;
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
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x50[i];
            self->unk_0x50[i] = 0;
            delete self->unk_0x60[i];
            self->unk_0x60[i] = 0;
            delete self->unk_0x70[i];
            self->unk_0x70[i] = 0;
            delete self->unk_0x80[i];
            self->unk_0x80[i] = 0;
            delete self->unk_0x90[i];
            self->unk_0x90[i] = 0;
            delete self->unk_0xA0[i];
            self->unk_0xA0[i] = 0;
            delete self->unk_0xB0[i];
            self->unk_0xB0[i] = 0;
            delete self->unk_0xC0[i];
            self->unk_0xC0[i] = 0;
            delete self->unk_0xD0[i];
            self->unk_0xD0[i] = 0;
            delete self->unk_0xE0[i];
            self->unk_0xE0[i] = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
