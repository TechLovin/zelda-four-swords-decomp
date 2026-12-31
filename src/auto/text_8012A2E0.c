// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkClass_8012A364 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ void* unk_0x23C[5]; /* objects released by fn_801EE434 */
} UnkClass_8012A364;

extern u8 lbl_8049E610[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

static inline void UnkClass_8012A364_Release(UnkClass_8012A364* self, s32 index) {
    fn_801EE434(self->unk_0x23C[index]);
    self->unk_0x23C[index] = NULL;
}

UnkClass_8012A364* fn_8012A2E0(UnkClass_8012A364* self, s16 shouldDelete) {
    int i;

    if (self != NULL) {
        self->vtable = lbl_8049E610;
        for (i = 0; i < 5; i++) {
            fn_801EE434(self->unk_0x23C[i]);
            self->unk_0x23C[i] = NULL;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
