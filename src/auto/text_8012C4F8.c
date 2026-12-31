// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkChild_8012C4F8 {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 unk_0xF4; /* flags */
} UnkChild_8012C4F8;

typedef struct UnkClass_8012C4F8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x384]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x388 */ UnkChild_8012C4F8* unk_0x388[4];
    /* 0x398 */ UnkChild_8012C4F8* unk_0x398[4];
    /* 0x3A8 */ UnkChild_8012C4F8* unk_0x3A8[4];
} UnkClass_8012C4F8;

extern u8 lbl_8049E770[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */

static inline void releaseChild(UnkChild_8012C4F8** ptr) {
    if (*ptr != NULL) {
        (*ptr)->unk_0xF4 |= 0x100;
        *ptr = NULL;
    }
}

static inline void UnkClass_8012C4F8_release(UnkClass_8012C4F8* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        releaseChild(&self->unk_0x388[i]);
        releaseChild(&self->unk_0x398[i]);
        releaseChild(&self->unk_0x3A8[i]);
    }
}

UnkClass_8012C4F8* fn_8012C4F8(UnkClass_8012C4F8* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_8049E770;
        for (i = 0; i < 4; i++) {
            releaseChild(&self->unk_0x388[i]);
            releaseChild(&self->unk_0x398[i]);
            releaseChild(&self->unk_0x3A8[i]);
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
