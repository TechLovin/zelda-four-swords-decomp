// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802CCA10 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C];
    /* 0x230 */ void* unk_0x230;
    /* 0x234 */ void* unk_0x234;
    /* 0x238 */ void* unk_0x238;
    /* 0x23C */ void* unk_0x23C;
} UnkStruct_802CCA10;

extern u8 lbl_804A9020[]; /* vtable */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_802CCA10* fn_802CCA10(UnkStruct_802CCA10* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A9020;
        if (self->unk_0x230 != NULL) {
            fn_801EE434(self->unk_0x230);
        }
        if (self->unk_0x234 != NULL) {
            fn_801EE434(self->unk_0x234);
        }
        if (self->unk_0x238 != NULL) {
            fn_801EE434(self->unk_0x238);
        }
        if (self->unk_0x23C != NULL) {
            fn_801EE434(self->unk_0x23C);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
