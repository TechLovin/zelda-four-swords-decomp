// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_803972A4 {
    /* 0x00 */ void** vtable;
} UnkMember_803972A4;

/* Base class destroyed by dtor_800788C0; so is the member at 0x38. */
typedef struct UnkObject_803972A4 {
    /* 0x00 */ void** vtable;
    /* 0x04 */ u8 unk_0x04[0x38 - 0x4];
    /* 0x38 */ UnkMember_803972A4 unk_0x38;
} UnkObject_803972A4;

extern void* lbl_804AF6E4[];
extern void* lbl_804AF72C[];

void* dtor_800788C0(void* self, s16 flag);
void dtor_80084580(void* ptr);

UnkObject_803972A4* fn_803972A4(UnkObject_803972A4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF72C;
        if (&self->unk_0x38 != NULL) {
            self->unk_0x38.vtable = lbl_804AF6E4;
            dtor_800788C0(&self->unk_0x38, 0);
        }
        dtor_800788C0(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
