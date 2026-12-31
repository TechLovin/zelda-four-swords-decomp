// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_802025C8 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_802025C8;

typedef struct UnkObject_802025C8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_802025C8 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x10];
    /* 0x2A8 */ u8 unk_0x2A8;
} UnkObject_802025C8;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern u8 lbl_804A48B0[]; /* vtable */
extern u8 lbl_804A58B4[]; /* vtable */

void* fn_801D30B8(void* self); /* base class constructor */
void dtor_801F593C(void* self, s16 shouldDelete);

static inline void UnkMember_802025C8_dtor(UnkMember_802025C8* self) {
    if (self != NULL && &self->vtable != NULL) {
        self->vtable = lbl_8049CC34;
    }
}

UnkObject_802025C8* fn_802025C8(UnkObject_802025C8* self) {
    UnkObject_802025C8 temp;

    fn_801D30B8(self);
    self->vtable = lbl_804A58B4;
    fn_801D30B8(&temp);
    /* inlined copy of the base class destructor, dtor_801D2C60 */
    temp.vtable = lbl_804A48B0;
    temp.vtable = lbl_804A4808;
    UnkMember_802025C8_dtor(&temp.unk_0x270);
    dtor_801F593C(&temp, 0);
    return self;
}
