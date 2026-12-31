// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

typedef struct UnkKey_803763F4 {
    /* 0x000 */ u8 unk_0x000[0x40];
    /* 0x040 */ f32 unk_0x040;
    /* 0x044 */ u8 unk_0x044[0x240 - 0x44];
    /* 0x240 */ s32 unk_0x240;
} UnkKey_803763F4;

#pragma cplusplus on
class UnkActor_803763F4 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg1, s32 arg2);
    /* 0x34 */ virtual bool unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x198 - 0x4];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
};

extern "C" {
extern const f32 lbl_80542F40; /* 32.0f */
extern const f32 lbl_80542F44; /* 0.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8108(UnkActor_803763F4* self, f32 arg1, u32 arg2, s32 arg3);
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D7D0(UnkList_8020D60C* self, s32 id);
void fn_802C2BD0(UnkKey_803763F4* self);
}

extern "C" void fn_803763F4(UnkActor_803763F4* self) {
    UnkStruct_804CB8B0* manager;
    UnkKey_803763F4* key;
    s32 id;

    switch (self->unk_0x234) {
        case 0:
            if (self->unk_0x230 == 0 || self->unkVirtual_0x34()) {
                id = self->mId;
                manager = fn_8020D58C();
                fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
            }
            break;
        case 1:
            id = fn_801F8108(self, lbl_80542F40, 'KEY0', -1);
            if (id >= 0) {
                key = (UnkKey_803763F4*)fn_801F666C(fn_801F856C(), id);
                if (key != NULL && key->unk_0x240 == 4 && key->unk_0x040 < lbl_80542F44) {
                    fn_802C2BD0(key);
                }
            }
            break;
    }
}
#pragma cplusplus reset
