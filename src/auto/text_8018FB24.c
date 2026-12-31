// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* Built by fn_80201D00. */
typedef struct UnkActor_80201D00 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x284]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x288 */ Vec3 unk_0x288[6];
    /* 0x2D0 */ Vec3 unk_0x2D0[20];
    /* 0x3C0 */ void* unk_0x3C0[3];
} UnkActor_80201D00;

extern u8 lbl_804A1FA0[]; /* vtable */

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag); /* base destructor */
void dtor_80084580(void* ptr); /* operator delete */

UnkActor_80201D00* fn_8018FB24(UnkActor_80201D00* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A1FA0;
        for (i = 0; i < 3; i++) {
            fn_801EE434(self->unk_0x3C0[i]);
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
