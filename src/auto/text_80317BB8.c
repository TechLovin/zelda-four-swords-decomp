// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8031709C UnkClass_8031709C;

/* Same class as in text_80317C38.c (its constructor). */
typedef struct UnkClass_80317C38 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x248]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x24C */ UnkClass_8031709C* unk_0x24C;
} UnkClass_80317C38;

extern void* lbl_804AADD8[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
UnkClass_8031709C* fn_80317060(UnkClass_8031709C* self, s16 shouldDelete);

UnkClass_80317C38* fn_80317BB8(UnkClass_80317C38* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AADD8;
        if (self->unk_0x24C != NULL) {
            fn_80317060(self->unk_0x24C, 1);
            self->unk_0x24C = NULL;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
