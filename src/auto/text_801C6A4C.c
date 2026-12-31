// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim; // size: 0x18

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ s32 unk_0x248; // state, set by fn_801C3B7C
    /* 0x24C */ u8 unk_0x24C[0x258 - 0x24C];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x338 - 0x25C];
    /* 0x338 */ s32 unk_0x338; // target index, -1 if none
    /* 0x33C */ s16 unk_0x33C; // angle
    /* 0x340 */ UnkAnim mAnim;
    /* 0x358 */ u8 unk_0x358[0x594 - 0x358];
    /* 0x594 */ u8 unk_0x594; // times the animation has finished
} UnkActor;

extern const f32 lbl_8053EEB0; /* 1.2f */

void fn_800FEB78(UnkAnim* self, s32 anim);
void fn_801C3B7C(void* arg0, u32 arg1); // sets the actor's state
u8 fn_801CAED4(UnkActor* self, s32 arg1);
s32 fn_801CD930(s16* value, s32 target, s32 step);
s32 fn_801D0280(UnkActor* self, s32 idx); /* angle to the target */
u8 fn_801D0B44(UnkActor* self, s32 idx);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

