// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x230]; /* includes the base class, destroyed by dtor_801F593C */
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x1328C];
    /* 0x1328C */ s32 unk_0x1328C;
} UnkScene;

extern void* lbl_8049CB04[]; /* vtable */
extern UnkStruct_8053AAF8* lbl_8053AAF8;

UnkScene* fn_802D6A9C(void);
void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void* dtor_801F593C(void* self, s16 flag); /* base destructor */
void dtor_80084580(void* ptr);             /* operator delete */

UnkActor* fn_80104894(UnkActor* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_8049CB04;
        if (self->unk_0x234 == 2 && lbl_8053AAF8->unk_0x4C != 9 && lbl_8053AAF8->unk_0x4C != 11) {
            UnkScene* scene = fn_802D6A9C();
            scene->unk_0x1328C = 0;
            fn_80138B7C(lbl_8053AAF8);
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
