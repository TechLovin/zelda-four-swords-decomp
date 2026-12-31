// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801D46FC {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801D46FC;

typedef struct UnkHolder_801D46FC {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ UnkMember_801D46FC unk_0x10;
} UnkHolder_801D46FC;

typedef struct UnkObject_801D46FC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801D46FC unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x1B0];
    /* 0x448 */ u8 unk_0x448[0x1C]; // member object destroyed by dtor_80217F80
    /* 0x464 */ u8 unk_0x464[0x60]; // member object destroyed by dtor_801EB8CC
    /* 0x4C4 */ u8 unk_0x4C4[0xA4]; // member object destroyed by dtor_801D7730
    /* 0x568 */ UnkHolder_801D46FC unk_0x568;
} UnkObject_801D46FC;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern u8 lbl_804A4958[]; /* vtable */

void dtor_80084580(void* ptr);
void* dtor_801D7730(void* self, s16 shouldDelete);
void* dtor_801EB8CC(void* self, s16 shouldDelete);
void* dtor_80217F80(void* self, s16 shouldDelete);
void dtor_801F593C(void* self, s16 shouldDelete);

static inline void destroyMember(UnkMember_801D46FC* member) {
    if (member != NULL && &member->vtable != NULL) {
        member->vtable = lbl_8049CC34;
    }
}

/* See dtor_801D69FC, the same destructor out of line. */
static inline void destroyHolder(UnkHolder_801D46FC* holder) {
    if (holder != NULL) {
        destroyMember(&holder->unk_0x10);
    }
}

UnkObject_801D46FC* fn_801D46FC(UnkObject_801D46FC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A4958;
        if (&self->unk_0x568 != NULL) {
            destroyMember(&self->unk_0x568.unk_0x10);
        }
        dtor_801D7730(self->unk_0x4C4, -1);
        dtor_801EB8CC(self->unk_0x464, -1);
        dtor_80217F80(self->unk_0x448, -1);
        if (self != NULL) {
            self->vtable = lbl_804A4808;
            destroyMember(&self->unk_0x270);
            dtor_801F593C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
