// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x29C]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x2A0 */ void* unk_0x2A0[4];
    /* 0x2B0 */ void* unk_0x2B0[4];
} UnkActor;

extern void* lbl_804ABA90[]; /* vtable */

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self); /* operator delete */

UnkActor* fn_80337010(UnkActor* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804ABA90;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x2A0[i]);
            fn_801EE434(self->unk_0x2B0[i]);
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
