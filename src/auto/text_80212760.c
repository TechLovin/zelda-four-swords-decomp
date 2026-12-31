// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkList {
    /* 0x00 */ s32 mEntries[32];
    /* 0x80 */ s32 mCount;
} UnkList; /* size = 0x84 */

typedef struct UnkMember_80212760 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_80212760;

/* built by fn_80212800 */
typedef struct UnkClass_80212800 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x194];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0xD4];
    /* 0x270 */ UnkMember_80212760 unk_0x270;
} UnkClass_80212800;

extern void* lbl_8049CC34[]; /* vtable */
extern void* lbl_804A4808[]; /* base class vtable */
extern void* lbl_804A6270[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
UnkList* fn_80212AC0(void);
void fn_80212BA0(UnkList* self, s32 value);

UnkClass_80212800* fn_80212760(UnkClass_80212800* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A6270;
        fn_80212BA0(fn_80212AC0(), self->unk_0x198);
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
