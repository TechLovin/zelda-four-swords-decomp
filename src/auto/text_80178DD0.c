// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkTarget_80178DD0 {
    /* 0x000 */ u8 unk_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
} UnkTarget_80178DD0;

typedef struct UnkActor_80178DD0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x90];
    /* 0x094 */ u16 mState;
    /* 0x096 */ u8 unk_0x96[0x1D2]; /* the base class ends in here, destroyed by dtor_801F593C */
    /* 0x268 */ s32 mTargetId; /* actor id, or -1 */
    /* 0x26C */ u8 unk_0x26C[0x94];
    /* 0x300 */ void* unk_0x300;
    /* 0x304 */ void* unk_0x304;
    /* 0x308 */ void* unk_0x308;
} UnkActor_80178DD0;

extern u8 lbl_804A0EDC[]; /* vtable */

void fn_801EE434(void* arg0);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* self);

#pragma exceptions on
UnkActor_80178DD0* fn_80178DD0(UnkActor_80178DD0* self, s16 flag) {
    if (self != NULL) {
        u16 state;

        self->vtable = lbl_804A0EDC;
        fn_801EE434(self->unk_0x300);
        fn_801EE434(self->unk_0x304);
        fn_801EE434(self->unk_0x308);
        state = self->mState;
        if (!state || state == 4 || state == 5 || state == 1 || state == 2 || state == 3) {
            s32 id = self->mTargetId;

            if (id >= 0) {
                UnkTarget_80178DD0* target = fn_801F666C(fn_801F856C(), id);

                if (target != NULL) {
                    self->mTargetId = -1;
                    target->unk_0x108 = 0;
                }
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma exceptions reset
