// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801C231C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801C231C;

typedef struct UnkClass_801C2414 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801C231C unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x10];
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9;
    /* 0x2AA */ s16 unk_0x2AA;
    /* 0x2AC */ s16 unk_0x2AC;
    /* 0x2B0 */ void* unk_0x2B0;    /* effect */
    /* 0x2B4 */ void* unk_0x2B4[3]; /* effects */
    /* 0x2C0 */ void* unk_0x2C0[5]; /* effects */
    /* 0x2D4 */ void* unk_0x2D4;
    /* 0x2D8 */ u8 unk_0x2D8[4][0x48];
    /* 0x3F8 */ u8 unk_0x3F8[0x40]; /* destroyed by fn_8021FAB8 */
} UnkClass_801C2414;

extern u8 lbl_8049CC34[];      /* vtable */
extern void* lbl_804A4310[];   /* vtable */
extern u8 lbl_804A4808[];      /* base class vtable */
void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void* fn_8021FAB8(void* self, s16 shouldDelete);

UnkClass_801C2414* fn_801C231C(UnkClass_801C2414* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A4310;
        fn_801EE434(self->unk_0x2B0);
        for (i = 0; i < 3; i++) {
            fn_801EE434(self->unk_0x2B4[i]);
        }
        for (i = 0; i < 5; i++) {
            fn_801EE434(self->unk_0x2C0[i]);
        }
        fn_8021FAB8(self->unk_0x3F8, -1);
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
