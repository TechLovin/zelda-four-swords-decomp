// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkTarget_80282958 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} UnkTarget_80282958;

typedef struct UnkActor_80282958 {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0xD78];
    /* 0x0D8C */ s32 mTargetId;
    /* 0x0D90 */ u8 unk_0x0D90;
    /* 0x0D91 */ u8 unk_0x0D91[0x4BC];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor_80282958;

extern const f32 lbl_80540360; /* 0.0f */
extern const f32 lbl_80540368;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_80245DB0(UnkActor_80282958* self);
u8 fn_80251AEC(UnkActor_80282958* self, s32 state); /* requests a state change */
void fn_80107360(UnkTarget_80282958* target);
void fn_802685D4(UnkActor_80282958* self);
void fn_8024BAEC(UnkActor_80282958* self);

void fn_80282958(UnkActor_80282958* self) {
    UnkTarget_80282958* target = fn_801F666C(fn_801F856C(), self->mTargetId);

    if (target != NULL) {
        self->mPos.x = target->mPos.x;
        self->mPos.y = target->mPos.y;
        self->mPos.z = target->mPos.z;
        self->mPos.y -= lbl_80540368;
    }
    self->mPos.z = lbl_80540360;
    if (fn_80245DB0(self) || self->unk_0x0D90 == 1) {
        self->unk_0x124D = 0;
        if (fn_80251AEC(self, 0x4D)) {
            if (target != NULL) {
                fn_80107360(target);
            }
            fn_802685D4(self);
        }
    }
    fn_8024BAEC(self);
}
