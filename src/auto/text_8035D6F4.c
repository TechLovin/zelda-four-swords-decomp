// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_8035D6F4 {
    /* 0x00 */ u8 unk_0x0[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 unk_0xF4;
} UnkChild_8035D6F4;

typedef struct UnkClass_8035D6F4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x270];
    /* 0x274 */ UnkChild_8035D6F4* unk_0x274;
    /* 0x278 */ UnkChild_8035D6F4* unk_0x278;
} UnkClass_8035D6F4;

extern u8 lbl_804A5958[]; /* base class vtable */
extern u8 lbl_804AD5B8[];

void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void dtor_80084580(void* ptr);                     /* operator delete */

UnkClass_8035D6F4* fn_8035D6F4(UnkClass_8035D6F4* self, s16 shouldDelete) {
    UnkChild_8035D6F4* child;

    if (self != NULL) {
        self->vtable = lbl_804AD5B8;
        child = self->unk_0x274;
        if (child != NULL) {
            child->unk_0xF4 |= 1;
            child->unk_0x24 = 1;
            self->unk_0x274 = NULL;
        }
        child = self->unk_0x278;
        if (child != NULL) {
            child->unk_0xF4 |= 1;
            child->unk_0x24 = 1;
            self->unk_0x278 = NULL;
        }
        if (self != NULL) {
            self->vtable = lbl_804A5958;
            dtor_801F593C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
