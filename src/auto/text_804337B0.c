// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class J2DPicture {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DPicture();
};

struct UnkStruct_804337B0 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DPicture* unk_0x04[2]; /* the members' class is a guess: only their virtual destructor is known */
    /* 0x0C */ J2DPicture* unk_0x0C;
    /* 0x10 */ J2DPicture* unk_0x10[2];
    /* 0x18 */ J2DPicture* unk_0x18[4];
    /* 0x28 */ J2DPicture* unk_0x28[3];
    /* 0x34 */ J2DPicture* unk_0x34;
    /* 0x38 */ u8 unk_0x38[0x4];
    /* 0x3C */ J2DPicture* unk_0x3C;
};

extern "C" {
extern u8 lbl_804B1668[]; /* UnkStruct_804337B0 vtable */

void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_804337B0* fn_804337B0(UnkStruct_804337B0* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B1668;
        for (s32 i = 0; i < 2; i++) {
            delete self->unk_0x04[i];
            self->unk_0x04[i] = 0;
            delete self->unk_0x10[i];
            self->unk_0x10[i] = 0;
        }
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x18[i];
            self->unk_0x18[i] = 0;
        }
        for (s32 i = 0; i < 3; i++) {
            delete self->unk_0x28[i];
            self->unk_0x28[i] = 0;
        }
        delete self->unk_0x34;
        self->unk_0x34 = 0;
        delete self->unk_0x0C;
        self->unk_0x0C = 0;
        delete self->unk_0x3C;
        self->unk_0x3C = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
