// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80214CE4 {
    /* 0x00 */ u8 unk_0x00[0x38];
    /* 0x38 */ u32 mFlags;
} UnkStruct_80214CE4;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x230 - 0x48];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x4EC - 0x24C];
    /* 0x4EC */ UnkStruct_80214CE4 unk_0x4EC;
} UnkActor;

static inline BOOL UnkActor_isAirborne(UnkActor* self) {
    return (self->unk_0x230 & 7) != 0;
}

extern const f32 lbl_8053EE08; /* 0.0f */
extern void* lbl_8053AC98;

u8 fn_801CD2F8(s32 layer);
void fn_801CE32C(UnkActor* self);
void fn_801CE5D4(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_80214994(UnkStruct_80214CE4* self);
void fn_80214CE4(UnkStruct_80214CE4* self);
u16 fn_8022461C(Vec3f* pos, s32 layer); /* the tile type at a position */
s32 fn_80226850(Vec3f* pos, s32 layer); /* the tile at a position */
void fn_802A381C(void* self, const Vec3f* pos, s32 layer, s32 tile);

void fn_801C2A84(UnkActor* self) {
    switch (self->mState) {
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x2F:
            self->mVelocity.x = lbl_8053EE08;
            self->mVelocity.y = lbl_8053EE08;
            self->mVelocity.z = lbl_8053EE08;
            break;
        default: {
            u32 flags = self->unk_0x230;
            u8 isAirborne = (flags & 7) != 0;

            if (!isAirborne) {
                fn_801CE32C(self);
            } else if (!(flags & 2)) {
                fn_801CE5D4(self);
            }
            fn_80214CE4(&self->unk_0x4EC);
            fn_80214994(&self->unk_0x4EC);
            if ((self->unk_0x4EC.mFlags & 1) && !fn_801CD2F8(self->mLayer) && self->mPos.z <= lbl_8053EE08) {
                switch (self->mState) {
                    case 0x0:
                    case 0x1:
                    case 0x2:
                    case 0x3:
                    case 0x4:
                    case 0x5:
                    case 0x6:
                    case 0x7:
                    case 0x8:
                    case 0x9:
                    case 0xB:
                    case 0xC:
                    case 0xD:
                    case 0xE:
                    case 0x17:
                    case 0x18:
                    case 0x19:
                    case 0x1A:
                    case 0x29:
                        break;
                    default:
                        if (fn_8022461C(&self->mPos, self->mLayer) == 0 &&
                            (u16)fn_80226850(&self->mPos, self->mLayer) != 0xAD) {
                            fn_802A381C(lbl_8053AC98, &self->mPos, self->mLayer, 0xAD);
                            fn_801F0E34(self, 0x3008A, 0);
                        }
                        break;
                }
            }
            break;
        }
    }
}
