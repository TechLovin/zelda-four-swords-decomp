// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801BCC40 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801BCC40;

typedef struct UnkClass_801BCC40 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x3C];
    /* 0x270 */ UnkMember_801BCC40 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x2C];
    /* 0x2C4 */ s32 unk_0x2C4; /* player index, -1 if none */
} UnkClass_801BCC40;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* base class vtable */
extern void* lbl_804A3E44[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
u8 fn_8022DD74(s32 player);

UnkClass_801BCC40* fn_801BCC40(UnkClass_801BCC40* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A3E44;
        if ((self->unk_0x230 & 0x8000) && self->unk_0x2C4 >= 0) {
            fn_8022DD74(self->unk_0x2C4);
        }
        if (self != NULL) {
            self->vtable = lbl_804A4808;
            if (&self->unk_0x270 != NULL && &self->unk_0x270.vtable != NULL) {
                self->unk_0x270.vtable = lbl_8049CC34;
            }
            dtor_801F593C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
