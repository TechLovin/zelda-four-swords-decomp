// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkList_801DAEAC {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 mEntries[30];
    /* 0x80 */ s32 mCount;
    /* 0x84 */ s16 unk_0x84;
} UnkList_801DAEAC; // size 0x88

typedef struct UnkMember_801DBEF4 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801DBEF4;

typedef struct UnkClass_801DBEF4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x168];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x28];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0xD4];
    /* 0x270 */ UnkMember_801DBEF4 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x4C];
    /* 0x2E4 */ void* unk_0x2E4;
} UnkClass_801DBEF4;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* base class vtable */
extern u8 lbl_804A4EE8[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
UnkList_801DAEAC* fn_801DAC6C(void);
void fn_801DAEAC(UnkList_801DAEAC* self, s32 value);
void fn_801EE434(void* arg0);

UnkClass_801DBEF4* fn_801DBEF4(UnkClass_801DBEF4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A4EE8;
        fn_801EE434(self->unk_0x2E4);
        self->unk_0x2E4 = NULL;
        if (self->unk_0x16C == -1) {
            fn_801DAEAC(fn_801DAC6C(), self->unk_0x198);
        }
        if (self != NULL) {
            self->vtable = lbl_804A4808;
            if (&self->unk_0x270 != NULL && &self->unk_0x270.vtable != NULL) {
                self->unk_0x270.vtable = lbl_8049CC34;
            }
            dtor_801F593C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
