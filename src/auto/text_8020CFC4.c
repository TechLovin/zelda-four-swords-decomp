// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053FA08;
extern const f32 lbl_8053FA0C;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801CD2F8(s32 index);
void fn_801F0E34(const UnkActor* actor, u32 soundId, s32 arg2);
u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
u8 fn_802DEB58(void);

void fn_8020CFC4(UnkActor* self) {
    switch (fn_8022461C(&self->mPos, self->mLayer)) {
    case 13:
        fn_8013CC50(self->mLayer, &self->mPos, 0x3D0, 0, 1, NULL, NULL, 1, lbl_8053FA0C);
        fn_8013CC50(self->mLayer, &self->mPos, 0x15B, 0, 1, NULL, NULL, 1, lbl_8053FA08);
        fn_8013CC50(self->mLayer, &self->mPos, 0x15C, -1, 0, NULL, NULL, 1, lbl_8053FA08);
        fn_801F0E34(self, 0x30022, 0);
        break;
    case 14:
        if (fn_801CD2F8(self->mLayer)) {
            fn_801F0E34(self, 0x4003E, 0);
        } else {
            fn_8013CC50(self->mLayer, &self->mPos, 0x2A9, -1, 0, NULL, NULL, 1, lbl_8053FA08);
            fn_8013CC50(self->mLayer, &self->mPos, 0x2AA, 0, 1, NULL, NULL, 1, lbl_8053FA08);
            if (fn_802DEB58()) {
                fn_801F0E34(self, 0x30022, 0);
            } else {
                fn_801F0E34(self, 0x5005F, 0);
            }
        }
        break;
    default:
        fn_801F0E34(self, 0x4003E, 0);
        break;
    }
}
