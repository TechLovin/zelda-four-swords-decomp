// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_804C92D0 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x78];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s16 unk_0x84;
} UnkStruct_804C92D0;

typedef struct UnkMember_801DA504 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801DA504;

/* See the constructor in text_801DA504.c */
typedef struct UnkClass_801DA504 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x26C];
    /* 0x270 */ UnkMember_801DA504 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x28];
    /* 0x2C0 */ void* unk_0x2C0[4];
} UnkClass_801DA504;

extern void* lbl_8049CC34[]; /* vtable */
extern void* lbl_804A4808[]; /* base class vtable */
extern void* lbl_804A4C58[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
UnkStruct_804C92D0* fn_801DAC6C(void);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

UnkClass_801DA504* fn_801DA438(UnkClass_801DA504* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        UnkStruct_804C92D0* instance;

        self->vtable = lbl_804A4C58;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x2C0[i]);
            self->unk_0x2C0[i] = NULL;
        }
        instance = fn_801DAC6C();
        instance->unk_0x0 = -1;
        fn_802D7440(fn_802D6A9C(), 1);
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
