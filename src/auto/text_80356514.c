// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Same class as in text_801FFC84.c (its constructor). */
typedef struct UnkActor_801FFC84 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2E0 - 0x4];
    /* 0x2E0 */ void* unk_0x2E0;
} UnkActor_801FFC84;

extern u8 lbl_804ACD70[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkActor_801FFC84* fn_80356514(UnkActor_801FFC84* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804ACD70;
        if (self->unk_0x2E0 != NULL) {
            fn_801EE434(self->unk_0x2E0);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
