// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

/* Actor built by fn_802029D0. */
typedef struct UnkActor_802C8E60 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x14[0x228];
    /* 0x23C */ s32 unk_0x23C;
} UnkActor_802C8E60;

extern u8 lbl_804A8E40[]; /* vtable */

void dtor_80084580(void* ptr);             /* operator delete */
void* dtor_801F593C(void* self, s16 flag); /* base destructor */
s32 fn_80226BC4(UnkVec2_80226AE0* pos, s32 layer);
s32 fn_802D4C10(void* self, s32 layer, u16 index);
void* fn_802D6A9C(void);
void fn_802D7D00(void* self, s32 layer, s32 index, u8 value);

static inline void Vec2_set(UnkVec2_80226AE0* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

UnkActor_802C8E60* fn_802C8E60(UnkActor_802C8E60* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804A8E40;
        if (self->unk_0x23C == 2) {
            UnkVec2_80226AE0 tilePos;
            s32 index;

            Vec2_set(&tilePos, self->mPosX, self->mPosY);
            index = fn_80226BC4(&tilePos, self->mLayer);
            index = fn_802D4C10(fn_802D6A9C(), self->mLayer, index);
            if (index != -1) {
                fn_802D7D00(fn_802D6A9C(), self->mLayer, index, 0);
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
