// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x258 - 0x234];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x290 - 0x25C];
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ u8 unk_0x294[0x2F8 - 0x294];
    /* 0x2F8 */ JPABaseEmitter* unk_0x2F8;
} UnkActor;

extern const f32 lbl_80541EBC;
extern const f32 lbl_80541EE8; /* 4.0f */

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_8013CB44(JPABaseEmitter* self, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);

void fn_80331C24(UnkActor* self) {
    JPABaseEmitter* emitter;
    s32 type;

    if (self->unk_0x290 == 0 || self->unk_0x290 == 6) {
        type = fn_8022461C(&self->mPos, self->mLayer);
        if (type == 0x39 &&
            ((self->unk_0x230 == 0 && self->unk_0x258 == 0) || self->unk_0x230 == 1) &&
            self->mPos.z < lbl_80541EE8) {
            fn_801F0E34(self, 0x4007F, 0);
            if (self->unk_0x2F8 == NULL) {
                self->unk_0x2F8 = fn_8013CC50(self->mLayer, &self->mPos, 0x4D2, 0, 3, NULL, NULL, 1, lbl_80541EBC);
            } else {
                fn_8013CB44(self->unk_0x2F8, &self->mPos, 0, 3, 1);
            }
        } else {
            emitter = self->unk_0x2F8;
            if (emitter != NULL) {
                emitter->mFlags |= 1;
                emitter->unk_0x24 = 1;
                self->unk_0x2F8 = NULL;
            }
        }
    }
}
