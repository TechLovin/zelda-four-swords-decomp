// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801B7784 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801B7784;

typedef struct UnkObject_801B7784 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801B7784 unk_0x270;
} UnkObject_801B7784;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A5630[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern s32 lbl_8053A160;

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);

UnkObject_801B7784* fn_801ED0AC(UnkObject_801B7784* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A5630;
        lbl_8053A160 = -1;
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
