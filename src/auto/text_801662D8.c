// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801662D8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x274];
    /* 0x278 */ void* unk_0x278[2];
} UnkStruct_801662D8;

extern u8 lbl_804A05E0[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkStruct_801662D8* fn_801662D8(UnkStruct_801662D8* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A05E0;
        for (i = 0; i < 2; i++) {
            fn_801EE434(self->unk_0x278[i]);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
