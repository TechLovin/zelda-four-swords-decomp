// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec3f;

typedef struct UnkEmitter {
    /* 0x00 */ u8 pad_0x00[0xA4];
    /* 0xA4 */ Vec3f mPos;
} UnkEmitter;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 pad_0x00[0xA4];
    /* 0xA4 */ Vec3f mGlobalTrs;
} JPABaseEmitter;

static inline void JPABaseEmitter_setGlobalTranslation(JPABaseEmitter* self, f32 x, f32 y, f32 z) {
    self->mGlobalTrs.x = x;
    self->mGlobalTrs.y = y;
    self->mGlobalTrs.z = z;
}

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053CE00;

f32 fn_802F5E9C(void* self, Vec3f* pos);

u8 fn_8013CB44(UnkEmitter* emitter, Vec3f* pos, s32 layer, s32 priority, u8 checkHeight) {
    BOOL result = FALSE;

    if (emitter != NULL) {
        f32 x, y, z;
        f32 offset;
        f32 height;

        if (checkHeight) {
            checkHeight = pos->z > lbl_8053CE00;
        }
        if (checkHeight && layer < 1) {
            layer++;
            priority--;
        }
        offset = (layer << 10) + (priority << 7);
        x = pos->x;
        y = pos->y + offset;
        z = pos->z + offset;
        height = fn_802F5E9C(lbl_8053AB10->unk_0x20, pos) - pos->z;
        emitter->mPos.x = x;
        emitter->mPos.y = y;
        z += height;
        emitter->mPos.z = z;
        result = TRUE;
    }
    return result;
}
