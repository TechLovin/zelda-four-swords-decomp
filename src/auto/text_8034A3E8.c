// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8034A3E8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x23C];
    /* 0x240 */ s32 mIds[14];
} UnkActor_8034A3E8;

extern u8 lbl_804AC810[]; /* vtable */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_801F3668(void* actor);
void* dtor_801F593C(void* self, s16 flag); /* base class destructor */
void dtor_80084580(void* ptr);

UnkActor_8034A3E8* fn_8034A3E8(UnkActor_8034A3E8* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804AC810;
        for (i = 0; i < 14; i++) {
            void* actor = fn_801F666C(fn_801F856C(), self->mIds[i]);
            if (actor != NULL) {
                fn_801F3668(actor);
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
