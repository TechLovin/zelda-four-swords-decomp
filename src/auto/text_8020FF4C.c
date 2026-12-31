// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x164 - 0x70];
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165[0x195 - 0x165];
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196[0x198 - 0x196];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
} UnkActor;

extern const f32 lbl_8053FAA0; /* 32.0f */
extern const f32 lbl_8053FAA4; /* 0.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F82CC(void* manager, UnkActor* self, u8 arg2, f32 maxHeightDiff); /* id of an overlapping actor, or -1 */
void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);

s32 fn_8020FF4C(UnkActor* self) {
    if (self->unk_0x060.right - self->unk_0x060.left > lbl_8053FAA4 &&
        self->unk_0x060.bottom - self->unk_0x060.top > lbl_8053FAA4) {
        s32 id = fn_801F82CC(fn_801F856C(), self, self->unk_0x195, lbl_8053FAA0);

        if (id >= 0 && id != self->mId) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != NULL) {
                if (actor->mType == 'SWBM') {
                    fn_801CB538(self->unk_0x004, &actor->mPos, 0, 0);
                }
                actor->unk_0x164 = 1;
            }
        }
    }
    return 0;
}
