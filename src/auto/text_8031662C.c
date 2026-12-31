// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_80316E34 UnkStruct_80316E34;

typedef struct UnkActor_8031662C {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 pad_0x238[0x254 - 0x238];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 pad_0x258[0x270 - 0x258];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ u8 pad_0x274[0x278 - 0x274];
    /* 0x278 */ UnkStruct_80316E34* unk_0x278;
} UnkActor_8031662C;

extern const s32 lbl_80471518[4];
extern const char lbl_80471528[]; // "enemy_both2_sob.bin"
extern const f32 lbl_80541888;

void fn_801F06F0(UnkActor_8031662C* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
void fn_801F0E34(UnkActor_8031662C* actor, u32 soundId, s32 arg2);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
s32 fn_80316E34(UnkStruct_80316E34* self);
s32 fn_80316E74(UnkStruct_80316E34* self, s32 arg1);

void fn_8031662C(UnkActor_8031662C* self) {
    s32 index;
    u32 soundId;

    if (self->unk_0x230 == 3) {
        return;
    }

    if (self->unk_0x234 == 1 && self->unk_0x254 >= 0) {
        soundId = fn_80316E74(self->unk_0x278, self->unk_0x254);
        if (fn_80316E34(self->unk_0x278) >= 0) {
            index = fn_80316E34(self->unk_0x278);
            if (soundId != 0xFFFFFFFF) {
                fn_801F0E34(self, soundId, 0);
            }
        } else {
            index = lbl_80471518[self->unk_0x270];
        }
    } else {
        index = lbl_80471518[self->unk_0x270];
    }

    fn_801F06F0(self, lbl_80471528, index + 0xC0, lbl_80541888, lbl_80541888, NULL, 7);
    fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, index + 0xC0, 0, 2, -1, 0, 0, 0);
}
