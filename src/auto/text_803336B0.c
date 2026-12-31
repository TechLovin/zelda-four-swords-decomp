// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803336B0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2F4 - 0x4];
    /* 0x2F4 */ void* unk_0x2F4;
    /* 0x2F8 */ void* unk_0x2F8;
    /* 0x2FC */ void* unk_0x2FC;
    /* 0x300 */ void* unk_0x300;
} UnkStruct_803336B0;

extern u8 lbl_804AB8C0[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_803336B0* fn_803336B0(UnkStruct_803336B0* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AB8C0;
        fn_801EE434(self->unk_0x2F4);
        fn_801EE434(self->unk_0x2F8);
        fn_801EE434(self->unk_0x2FC);
        fn_801EE434(self->unk_0x300);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
