// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8031709C UnkClass_8031709C;

/* Same class as in text_80316A60.c (its constructor). */
typedef struct UnkActor_80316A60 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x278 - 0x4]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x278 */ UnkClass_8031709C* unk_0x278;
} UnkActor_80316A60;

extern u8 lbl_804AAD60[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
UnkClass_8031709C* fn_80317060(UnkClass_8031709C* self, s16 shouldDelete);

UnkActor_80316A60* fn_803169E0(UnkActor_80316A60* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AAD60;
        if (self->unk_0x278 != NULL) {
            fn_80317060(self->unk_0x278, 1);
            self->unk_0x278 = NULL;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
