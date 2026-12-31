// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_802CAEB0 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_802CAEB0;

typedef struct UnkClass_802CAEB0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x230];
    /* 0x234 */ UnkChild_802CAEB0* unk_0x234[4];
} UnkClass_802CAEB0;

extern u8 lbl_804A8F74[]; /* vtable */

void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void dtor_80084580(void* ptr);                     /* operator delete */

UnkClass_802CAEB0* fn_802CAEB0(UnkClass_802CAEB0* self, s16 shouldDelete) {
    UnkChild_802CAEB0* child;
    int i;

    if (self != NULL) {
        self->vtable = lbl_804A8F74;
        for (i = 0; i < 4; i++) {
            child = self->unk_0x234[i];
            if (child != NULL) {
                child->unk_0xF4 |= 1;
                child->unk_0x24 = 1;
                self->unk_0x234[i] = NULL;
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
