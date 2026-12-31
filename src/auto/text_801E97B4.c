// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801E97B4 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801E97B4;

typedef struct UnkObject_801E97B4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801E97B4 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x128];
    /* 0x3C0 */ void* unk_0x3C0;
} UnkObject_801E97B4;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* base class vtable */
extern u8 lbl_804A5568[]; /* vtable */
void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkObject_801E97B4* fn_801E97B4(UnkObject_801E97B4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A5568;
        fn_801EE434(self->unk_0x3C0);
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
