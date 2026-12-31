// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3_80292944 {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3_80292944;

typedef struct UnkActor_80292944 {
    /* 0x0000 */ u8 pad_0x0000[0x8];
    /* 0x0008 */ UnkVec3_80292944 mPos;
    /* 0x0014 */ u8 pad_0x0014[0x2F4 - 0x14];
    /* 0x02F4 */ UnkVec3_80292944 unk_0x02F4;
    /* 0x0300 */ u8 pad_0x0300[0x3B4 - 0x300];
    /* 0x03B4 */ s32 unk_0x03B4;
    /* 0x03B8 */ u8 pad_0x03B8[0x458 - 0x3B8];
    /* 0x0458 */ u8 unk_0x0458;
    /* 0x0459 */ u8 pad_0x0459[0xD68 - 0x459];
    /* 0x0D68 */ s32 unk_0x0D68;
    /* 0x0D6C */ u8 pad_0x0D6C[0x124D - 0xD6C];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor_80292944;

extern const f32 lbl_805405A8;

void fn_80241454(UnkActor_80292944* self, s32 arg1);
u8 fn_8025F684(UnkActor_80292944* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void* fn_802D6A9C(void);
void fn_801F349C(void* actor, s32 arg1, UnkVec3_80292944* pos);

void fn_80292944(UnkActor_80292944* self) {
    fn_80241454(self, 1);
    self->unk_0x124D = 1;
    self->unk_0x0458 = 0;
    self->unk_0x02F4.x = self->mPos.x;
    self->unk_0x02F4.y = self->mPos.y;
    self->unk_0x02F4.z = self->mPos.z;
    self->unk_0x02F4.z += lbl_805405A8;
    if (fn_8025F684(self)) {
        s32 id = self->unk_0x0D68;
        if (id >= 0) {
            void* actor = fn_801F666C(fn_801F856C(), id);
            fn_802D6A9C();
            if (actor != NULL) {
                fn_801F349C(actor, self->unk_0x03B4, &self->unk_0x02F4);
            }
        }
    }
}
