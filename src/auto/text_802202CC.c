// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_802202CC {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_802202CC;

typedef struct UnkObject_802202CC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_802202CC unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x14];
    /* 0x2AC */ void* unk_0x2AC;
} UnkObject_802202CC;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern u8 lbl_804A48B0[]; /* vtable */
extern u8 lbl_804A6828[]; /* vtable */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkObject_802202CC* fn_802202CC(UnkObject_802202CC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A6828;
        fn_801EE434(self->unk_0x2AC);
        if (self != NULL) {
            self->vtable = lbl_804A48B0;
            if (self != NULL) {
                self->vtable = lbl_804A4808;
                if (&self->unk_0x270 != NULL && &self->unk_0x270.vtable != NULL) {
                    self->unk_0x270.vtable = lbl_8049CC34;
                }
                dtor_801F593C(self, 0);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
