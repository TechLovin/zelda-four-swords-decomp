// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802B74F4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x230 - 0x4];
    /* 0x230 */ void* unk_0x230;
} UnkStruct_802B74F4;

extern u8 lbl_804A87A8[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_802B74F4* fn_802B74F4(UnkStruct_802B74F4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A87A8;
        if (self->unk_0x230 != NULL) {
            fn_801EE434(self->unk_0x230);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
