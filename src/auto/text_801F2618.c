// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f unk_0x018;
    /* 0x024 */ u8 unk_0x024[0x80 - 0x24];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u8 unk_0x090[0x174 - 0x90];
    /* 0x174 */ s32 unk_0x174;
} UnkActor;

u8 fn_801F23BC(UnkActor* actor, s32 layer, const Vec3f* pos, const Vec3f* prevPos, const UnkBox* box, Vec3f* outPos,
               Vec3f* outNormal, s32 arg7);

BOOL fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2) {
    u8 result = FALSE;
    Vec3f hitPos;
    Vec3f hitNormal;

    if (actor->unk_0x174 <= 0 && fn_801F23BC(actor, actor->mLayer, &actor->mPos, &actor->unk_0x018,
                                             &actor->unk_0x080, &hitPos, &hitNormal, arg2)) {
        actor->mPos.x = hitPos.x;
        actor->mPos.y = hitPos.y;
        actor->mPos.z = hitPos.z;
        if (normal != NULL) {
            normal->x = hitNormal.x;
            normal->y = hitNormal.y;
            normal->z = hitNormal.z;
        }
        result = TRUE;
    }
    return result;
}
