// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* constructed by fn_802007A0 */
typedef struct UnkActor_802007A0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x284]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x288 */ Vec3 unk_0x288[4];
    /* 0x2B8 */ void* unk_0x2B8[2];
} UnkActor_802007A0;

extern u8 lbl_804A35AC[]; /* vtable */

void fn_801EE434(void* arg0);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

UnkActor_802007A0* fn_801B22F4(UnkActor_802007A0* self, s16 flag) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A35AC;
        for (i = 0; i < 2; i++) {
            fn_801EE434(self->unk_0x2B8[i]);
        }
        fn_802D7440(fn_802D6A9C(), 1);
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
