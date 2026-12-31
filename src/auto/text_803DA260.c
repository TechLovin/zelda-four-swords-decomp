// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* constructed by fn_80202C34 */
typedef struct UnkActor_80202C34 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x25C]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x260 */ Vec3 unk_0x260[4];
    /* 0x290 */ void* unk_0x290[4];
} UnkActor_80202C34;

extern void* lbl_804B0478[]; /* vtable */

void fn_801EE434(void* arg0);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

UnkActor_80202C34* fn_803DA260(UnkActor_80202C34* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804B0478;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x290[i]);
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
