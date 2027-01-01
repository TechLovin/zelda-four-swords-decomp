// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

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
    /* 0x004 */ u32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x98 - 0x70];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x164 - 0x9C];
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165[0x195 - 0x165];
    /* 0x195 */ u8 unk_0x195;
    /* 0x196 */ u8 unk_0x196[0x198 - 0x196];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x1DC - 0x1A4];
    /* 0x1DC */ u8 unk_0x1DC[0x248 - 0x1DC]; /* see fn_801EAC54 */
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2AC - 0x24C];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s16 mAngle;
} UnkActor;

extern const f32 lbl_8053F5C4; /* 0.0f */
extern const f32 lbl_8053F5C8;
extern const f32 lbl_8053F650;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F82CC(void* manager, UnkActor* self, u8 arg2, f32 maxHeightDiff); /* id of an overlapping actor, or -1 */
void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
void fn_801E728C(UnkActor* self, s32 state); /* sets the state */
s32 fn_801E9B58(UnkActor* self);             /* id of an overlapping fire actor, or -1 */
void fn_801E9C00(s16 angle, Vec2f* out);
u8 fn_801EAC54(void* self, s32 id);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
f32 fn_80210AF8(s32 index); /* y offset */
f32 fn_80210B34(s32 index); /* x offset */
s32 fn_802BA9F8(void* actor); /* the 'FIRE' actor's state */
