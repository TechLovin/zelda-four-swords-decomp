// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_802A7F58 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x234];
    /* 0x238 */ void* unk_0x238;
} UnkStruct_802A7F58;

#pragma exceptions on

extern u8 lbl_804A7FB8[]; /* vtable */
void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
UnkStruct_802A7F58* fn_802A7F58(UnkStruct_802A7F58* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A7FB8;
        if (self->unk_0x238 != NULL) {
            fn_801EE434(self->unk_0x238);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
