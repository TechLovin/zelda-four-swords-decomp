// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

typedef struct UnkTarget_80171A28 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkTarget_80171A28;

typedef struct UnkActor_80171A28 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x94 - 0x004];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x108 - 0x096];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x26C - 0x10C];
    /* 0x26C */ s32 unk_0x26C; /* actor id */
    /* 0x270 */ u8 unk_0x270[0x28C - 0x270];
    /* 0x28C */ void* unk_0x28C;
} UnkActor_80171A28;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern u8 lbl_804A0810[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void fn_801EE434(void* arg0);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

UnkActor_80171A28* fn_80171A28(UnkActor_80171A28* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A0810;
        if (self->unk_0x094 != 5) {
            s32 id;

            if (lbl_8053AAF8->unk_0x4C != 9 && lbl_8053AAF8->unk_0x4C != 11 && self->unk_0x108 != 0) {
                fn_80138B7C(lbl_8053AAF8);
            }
            id = self->unk_0x26C;
            if (id != 0) {
                UnkTarget_80171A28* target = fn_801F666C(fn_801F856C(), id);
                if (target != NULL) {
                    target->unk_0x11C = 0;
                }
            }
        }
        fn_801EE434(self->unk_0x28C);
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
