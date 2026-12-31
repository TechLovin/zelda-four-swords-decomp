// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801C1440 UnkStruct_801C1440;

typedef struct UnkMember_801C5680 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801C5680;

typedef struct UnkObject_801C5680 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x194];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0xD4];
    /* 0x270 */ UnkMember_801C5680 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x254];
    /* 0x4EC */ u8 unk_0x4EC[1]; /* object destroyed by dtor_80214F9C, size unknown */
} UnkObject_801C5680;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A43E8[]; /* vtable */
extern u8 lbl_804A46F4[]; /* vtable */
extern u8 lbl_804A4808[]; /* vtable */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80214F9C(void* self, s16 shouldDelete);
UnkStruct_801C1440* fn_801C0D70(void); /* returns the lbl_804C7E70 singleton */
void fn_801C1440(UnkStruct_801C1440* self, s32 value);

UnkObject_801C5680* fn_801C5680(UnkObject_801C5680* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A43E8;
        fn_801C1440(fn_801C0D70(), self->unk_0x198);
        dtor_80214F9C(self->unk_0x4EC, -1);
        if (self != NULL) {
            self->vtable = lbl_804A46F4;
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
