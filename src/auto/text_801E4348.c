// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size: 0x10

typedef struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2; // size: 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

typedef struct UnkActor_801E4348 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
} UnkActor_801E4348;

s32 fn_8023AE34(UnkRect* rect, s32 layer, UnkVec2* outPos); /* returns a player index, or < 0 */
u8 fn_801CC730(s32 playerIndex, s32* outId, Vec3f* pos);
u8 fn_801CC820(s32 playerIndex, Vec3f* pos);
void fn_801CB688(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
void fn_801D5D84(UnkActor_801E4348* self, s32 state);
void fn_801F0E34(UnkActor_801E4348* actor, u32 soundId, s32 arg2);
void fn_801F317C(UnkActor_801E4348* actor, UnkRect* rect);

static inline BOOL isFlag(const UnkActor_801E4348* self, u32 flag) {
    return (self->unk_0x230 & flag) != 0;
}

/* whether an arrow can hit the actor in its current state */
static inline u8 isHittableState(const UnkActor_801E4348* self) {
    u8 result = TRUE;

    switch (self->unk_0x248) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            result = FALSE;
            break;
    }
    return result;
}

BOOL fn_801E4348(UnkActor_801E4348* self) {
    BOOL result = FALSE;

    if (isHittableState(self) && isFlag(self, 0x2000)) {
        UnkRect rect;
        Vec3f pos;
        UnkVec2 hitPos;
        s32 playerIndex;

        fn_801F317C(self, &rect);
        playerIndex = fn_8023AE34(&rect, self->mLayer, &hitPos);
        if (playerIndex >= 0) {
            switch (self->unk_0x248) {
                case 12:
                case 13:
                case 19:
                    if (fn_801CC730(playerIndex, NULL, NULL)) {
                        result = TRUE;
                    }
                    break;
                default:
                    if (fn_801CC820(playerIndex, NULL)) {
                        f32 z = self->mPos.z;

                        pos.x = hitPos.x;
                        pos.y = hitPos.y + z;
                        pos.z = z;
                        fn_801CB688(self->mLayer, &pos, 1, 1);
                        fn_801F0E34(self, 0x5003C, 0);
                        switch (self->unk_0x248) {
                            case 10:
                            case 14:
                            case 15:
                            case 16:
                            case 17:
                            case 18:
                            case 20:
                                fn_801D5D84(self, 11);
                                break;
                        }
                        result = TRUE;
                    }
                    break;
            }
        }
    }
    return result;
}
