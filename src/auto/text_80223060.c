// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkTarget_80223060 {
    /* 0x000 */ u8 unk_0x000[0x108];
    /* 0x108 */ s32 unk_0x108;
} UnkTarget_80223060;

typedef struct UnkMember_80223060 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_80223060;

typedef struct UnkActor_80223060 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_80223060 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x20];
    /* 0x2B8 */ s32 unk_0x2B8; /* actor id */
} UnkActor_80223060;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */
extern u8 lbl_804A6A00[]; /* vtable */
extern u8 lbl_804A6C38[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

UnkActor_80223060* fn_80223060(UnkActor_80223060* self, s16 shouldDelete) {
    if (self != NULL) {
        s32 id;

        self->vtable = lbl_804A6C38;
        id = self->unk_0x2B8;
        if (id >= 0) {
            UnkTarget_80223060* target = fn_801F666C(fn_801F856C(), id);
            if (target != NULL) {
                target->unk_0x108 = 0;
            }
            self->unk_0x2B8 = -1;
        }
        if (self != NULL) {
            self->vtable = lbl_804A6A00;
            if (self != NULL) {
                self->vtable = lbl_804A4808;
                if (&self->unk_0x270 != NULL && &self->unk_0x270.vtable != NULL) {
                    self->unk_0x270.vtable = lbl_8049CC34;
                }
                dtor_801F593C(self, 0);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
