// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80183C54 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ void* unk_0x270;
} UnkStruct_80183C54;

extern u8 lbl_804A1790[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_80183C54* fn_80183C54(UnkStruct_80183C54* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A1790;
        fn_801EE434(self->unk_0x270);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
