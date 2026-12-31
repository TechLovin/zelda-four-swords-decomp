// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804C92D0 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x78];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s16 unk_0x84;
} UnkStruct_804C92D0;

typedef struct UnkMember_801D30B8 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801D30B8;

typedef struct UnkStruct_801D30B8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801D30B8 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x10];
    /* 0x2A8 */ u8 unk_0x2A8;
} UnkStruct_801D30B8;

extern void* lbl_8049CC34[]; /* vtable */
extern void* lbl_804A4808[]; /* base class vtable */
extern void* lbl_804A4F90[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
UnkStruct_804C92D0* fn_801DAC6C(void);

UnkStruct_801D30B8* fn_801DC990(UnkStruct_801D30B8* self, s16 shouldDelete) {
    if (self != NULL) {
        UnkStruct_804C92D0* instance;

        self->vtable = lbl_804A4F90;
        instance = fn_801DAC6C();
        instance->unk_0x4 = -1;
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
