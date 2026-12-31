// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_8020F474 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_8020F474;

/* built by fn_8020F510 */
typedef struct UnkClass_8020F510 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x26C];
    /* 0x270 */ UnkMember_8020F474 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x10];
    /* 0x2A8 */ f32 unk_0x2A8;
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ void* unk_0x2B0;
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkClass_8020F510;

extern void* lbl_8049CC34[]; /* vtable */
extern void* lbl_804A4808[]; /* base class vtable */
extern void* lbl_804A6004[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkClass_8020F510* fn_8020F474(UnkClass_8020F510* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A6004;
        fn_801EE434(self->unk_0x2B0);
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
