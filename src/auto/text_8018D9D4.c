// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[4];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;


#pragma exceptions on

typedef struct UnkStruct_8018D9D4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x268];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0xB8];
    /* 0x328 */ void* unk_0x328;
    /* 0x32C */ void* unk_0x32C;
    /* 0x330 */ void* unk_0x330;
} UnkStruct_8018D9D4;

extern u8 lbl_804A1E50[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_8022ADCC(void);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_802D8050(void* self, s32 arg1, u8 arg2, s8 arg3);

UnkStruct_8018D9D4* fn_8018D9D4(UnkStruct_8018D9D4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A1E50;
        fn_801EE434(self->unk_0x328);
        fn_801EE434(self->unk_0x32C);
        fn_801EE434(self->unk_0x330);
        if (self->unk_0x26C == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8018E890(void) {

}

void fn_8018E894(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x234) = arg1;
}

extern UnkStruct_8053AAF8* lbl_8053AAF8;
void fn_80138A30(void* arg0);
void fn_8018E89C(void) {
    fn_80138A30(lbl_8053AAF8);
}

void fn_8018E8C0(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_8018E8DC(s32 arg0, u8 arg1, s8 arg2) {
    fn_802D8050(fn_802D6A9C(), arg0, arg1, arg2);
}

void* fn_802D800C(void* manager, s32 id);
void* fn_8018E930(s32 id) {
    return fn_802D800C(fn_802D6A9C(), id);
}

