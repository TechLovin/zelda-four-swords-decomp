// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802B114C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ void* unk_0x230;
    /* 0x234 */ void* unk_0x234;
} UnkStruct_802B114C;

extern u8 lbl_804A8520[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_802B114C* fn_802B114C(UnkStruct_802B114C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A8520;
        if (self->unk_0x230 != NULL) {
            fn_801EE434(self->unk_0x230);
        }
        if (self->unk_0x234 != NULL) {
            fn_801EE434(self->unk_0x234);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
