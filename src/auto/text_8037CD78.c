// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8031709C UnkClass_8031709C;

typedef struct UnkClass_8037CE00 {
    /* 0x000 */ void** mVtable;
    /* 0x004 */ u8 unk_0x4[0x270]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x274 */ UnkClass_8031709C* unk_0x274;
    /* 0x278 */ void* unk_0x278;
} UnkClass_8037CE00;

extern void* lbl_804AEED0[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base destructor */
void fn_801EE434(void* arg0);
UnkClass_8031709C* fn_80317060(UnkClass_8031709C* self, s16 shouldDelete);

UnkClass_8037CE00* fn_8037CD78(UnkClass_8037CE00* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mVtable = lbl_804AEED0;
        if (self->unk_0x274 != NULL) {
            fn_80317060(self->unk_0x274, 1);
        }
        if (self->unk_0x278 != NULL) {
            fn_801EE434(self->unk_0x278);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
