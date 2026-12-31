// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
} UnkActor;

static inline void* UnkActor_getLayer(UnkActor* actor) {
    return actor->unk_0x04;
}

static inline Vec3f* UnkActor_getPos(UnkActor* actor) {
    return &actor->mPos;
}

#pragma exceptions on
extern const f32 lbl_8053FA08;
void* fn_8013CC50(void* self, Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8020CF7C(UnkActor* actor) {
    fn_8013CC50(actor->unk_0x04, &actor->mPos, 0x48D, 0, 0, NULL, NULL, 1, lbl_8053FA08);
}
