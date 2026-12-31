// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804CE640 UnkStruct_804CE640;

typedef struct UnkMember_8021ED04 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_8021ED04;

typedef struct UnkClass_8021ED04 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x194];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x94];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x3C];
    /* 0x270 */ UnkMember_8021ED04 unk_0x270;
    /* 0x298 */ u8 unk_0x298[0x38];
    /* 0x2D0 */ void* unk_0x2D0;
    /* 0x2D4 */ void* unk_0x2D4;
} UnkClass_8021ED04;

extern u8 lbl_8049CC34[]; /* vtable */
extern u8 lbl_804A4808[]; /* base class vtable */
extern void* lbl_804A6708[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
UnkStruct_804CE640* fn_8021F064(void); /* returns the single instance */
void fn_8021F1F0(UnkStruct_804CE640* self, s32 value); /* removes value from its list */

UnkClass_8021ED04* fn_8021ED04(UnkClass_8021ED04* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A6708;
        fn_801EE434(self->unk_0x2D0);
        fn_801EE434(self->unk_0x2D4);
        if (self->unk_0x230 & 0x4000) {
            fn_8021F1F0(fn_8021F064(), self->unk_0x198);
        }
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
