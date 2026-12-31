// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801080E8 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801080E8;

typedef struct UnkObject_801080E8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ UnkMember_801080E8 unk_0x230;
} UnkObject_801080E8;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_8049CCF0[]; /* vtable */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);

UnkObject_801080E8* fn_801080E8(UnkObject_801080E8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049CCF0;
        if (&self->unk_0x230 != NULL && &self->unk_0x230.vtable != NULL) {
            self->unk_0x230.vtable = lbl_8049CC34;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
