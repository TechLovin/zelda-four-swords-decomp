// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

typedef struct Vec3_80351F28 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3_80351F28;

struct UnkRect_80351F28 {
    /* 0x0 */ f32 mMinX;
    /* 0x4 */ f32 mMinY;
    /* 0x8 */ f32 mMaxX;
    /* 0xC */ f32 mMaxY;

    bool contains(const Vec3_80351F28& pos) const {
        return pos.x >= mMinX && pos.y >= mMinY && pos.x < mMaxX && pos.y < mMaxY;
    }
};

/* The 'TZOK' actors counted by the switch. */
struct UnkTarget_80351F28 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3_80351F28 mPos;
    /* 0x18 */ u8 unk_0x18[0x94 - 0x18];
    /* 0x94 */ s16 unk_0x94; /* set while inside the area */
    /* 0x96 */ u8 unk_0x96[0xC4 - 0x96];
    /* 0xC4 */ u8 unk_0xC4;
    /* 0xC5 */ u8 unk_0xC5[0xD8 - 0xC5];
    /* 0xD8 */ s32 unk_0xD8;
};

class UnkActor_80351F28 {
public:
    /* 0x08 */ virtual void unk_vt08();
    /* 0x0C */ virtual void unk_vt0C();
    /* 0x10 */ virtual void unk_vt10();
    /* 0x14 */ virtual void unk_vt14();
    /* 0x18 */ virtual void unk_vt18();
    /* 0x1C */ virtual void unk_vt1C();
    /* 0x20 */ virtual void unk_vt20();
    /* 0x24 */ virtual void unk_vt24();
    /* 0x28 */ virtual void unk_vt28();
    /* 0x2C */ virtual void unk_vt2C();
    /* 0x30 */ virtual void unk_vt30(s32 arg0, s32 on);
    /* 0x34 */ virtual u8 unk_vt34();

    u8 isComplete() const { return mCount >= mRequiredCount; }

    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ u8 unk_0x08[0x234 - 0x8];
    /* 0x234 */ s32 mRequiredCount;
    /* 0x238 */ s32 mCount;
    /* 0x23C */ s32 mSwitch;
    /* 0x240 */ UnkRect_80351F28 mArea;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
};

/* The table of text_80204638.c. */
struct SlotTable {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ void* unk_0x4[10][2]; /* actors */
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ Vec3_80351F28 unk_0x58[10];
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x00[0x10C];
    /* 0x10C */ s32 unk_0x10C; /* number of actors still missing */
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8053AD78* lbl_8053AD78;
extern const f32 lbl_80542680; /* 8.0f */

void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
void* fn_801F856C(void); /* actor manager */
SlotTable* fn_80204638(void);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_8030C058(void* camera, UnkRect_80351F28* area);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80351F28(UnkActor_80351F28* self) {
    s32 id = -1;
    s32 bit;

    self->mCount = 0;
    while (true) {
        id = fn_801F78F4(fn_801F856C(), 'TZOK', id);
        if (id < 0) {
            break;
        }
        UnkTarget_80351F28* target = (UnkTarget_80351F28*)fn_801F666C(fn_801F856C(), id);
        if (target == NULL) {
            continue;
        }
        if (self->unk_0x04 == target->unk_0x04 && (target->mPos.z < lbl_80542680 || target->unk_0xD8 > 0) &&
            target->unk_0xC4 == 0 && self->mArea.contains(target->mPos) == true &&
            !fn_802D800C(fn_802D6A9C(), self->mSwitch)) {
            target->unk_0x94 = 1;
            self->mCount++;
        } else {
            target->unk_0x94 = 0;
        }
    }

    lbl_8053AD78->unk_0x10C = self->mRequiredCount - self->mCount;
    if (self->mCount > 0) {
        fn_8030C058(lbl_8053AB10->unk_0x24, &self->mArea);
    }
    if (self->isComplete() == TRUE && !self->unk_vt34()) {
        self->unk_vt30(0xFF, 1);
        SlotTable* table = (SlotTable*)fn_80204638();
        table->unk_0x0 = 1;
    }
    bit = self->mSwitch;
    if (bit > 0 && fn_802D800C(fn_802D6A9C(), bit) == 1 && self->unk_vt34() == 1) {
        self->unk_vt30(0xFF, 0);
    }
}
#pragma cplusplus reset
