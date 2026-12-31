// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkSub_8021BD18 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkSub_8021BD18;

typedef struct UnkStruct_801D789C {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ UnkSub_8021BD18 unk_0xC;
} UnkStruct_801D789C; // size 0x18

typedef struct UnkStruct_801D7830 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x08 */ f32 mVelocityX;
    /* 0x0C */ f32 mVelocityY;
    /* 0x10 */ f32 mVelocityZ;
} UnkStruct_801D7830; // size 0x14

typedef struct UnkStruct_80218020 {
    /* 0x00 */ s32 unk_0x00[6];
    /* 0x18 */ void* mOwner;
} UnkStruct_80218020; // size 0x1C

typedef struct UnkStruct_801E4B0C {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ s16 unk_0x04;
    /* 0x06 */ s16 unk_0x06;
    /* 0x08 */ s16 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkStruct_801E4B0C; // size 0x14

/* Destructor: fn_801D46FC. */
typedef struct UnkActor_801D686C {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ UnkStruct_801D789C unk_0x2A8[4];
    /* 0x308 */ UnkStruct_801D7830 unk_0x308[16];
    /* 0x448 */ UnkStruct_80218020 unk_0x448; /* destroyed by dtor_80217F80 */
    /* 0x464 */ u8 unk_0x464[0x60];           /* built by fn_801EB950, destroyed by dtor_801EB8CC */
    /* 0x4C4 */ u8 unk_0x4C4[0x68];           /* built by fn_801D77B4, destroyed by dtor_801D7730 */
    /* 0x52C */ UnkStruct_801E4B0C unk_0x52C;
    /* 0x540 */ UnkStruct_801E4B0C unk_0x540;
    /* 0x554 */ UnkStruct_801E4B0C unk_0x554;
    /* 0x568 */ u8 unk_0x568[0x48]; /* built by fn_801E6AB8, destroyed by dtor_801D69FC */
    /* 0x5B0 */ s32 unk_0x5B0;
    /* 0x5B4 */ s32 unk_0x5B4;
    /* 0x5B8 */ s32 unk_0x5B8;
    /* 0x5BC */ f32 unk_0x5BC;
    /* 0x5C0 */ f32 unk_0x5C0;
    /* 0x5C4 */ f32 unk_0x5C4;
    /* 0x5C8 */ f32 unk_0x5C8;
    /* 0x5CC */ u8 unk_0x5CC;
    /* 0x5CD */ u8 unk_0x5CD;
    /* 0x5CE */ u8 unk_0x5CE;
    /* 0x5CF */ u8 unk_0x5CF;
    /* 0x5D0 */ u8 unk_0x5D0;
    /* 0x5D1 */ u8 unk_0x5D1;
    /* 0x5D2 */ s16 unk_0x5D2;
    /* 0x5D4 */ s16 unk_0x5D4; /* angle */
    /* 0x5D8 */ s32 unk_0x5D8;
    /* 0x5DC */ s32 unk_0x5DC;
    /* 0x5E0 */ f32 unk_0x5E0;
    /* 0x5E4 */ f32 unk_0x5E4;
    /* 0x5E8 */ u8 unk_0x5E8;
    /* 0x5E9 */ u8 unk_0x5E9;
    /* 0x5EC */ f32 unk_0x5EC;
    /* 0x5F0 */ f32 unk_0x5F0;
    /* 0x5F4 */ f32 unk_0x5F4;
    /* 0x5F8 */ f32 unk_0x5F8;
    /* 0x5FC */ s32 unk_0x5FC;
    /* 0x600 */ f32 unk_0x600;
    /* 0x604 */ f32 unk_0x604;
    /* 0x608 */ f32 unk_0x608;
    /* 0x60C */ f32 unk_0x60C;
    /* 0x610 */ f32 unk_0x610;
    /* 0x614 */ f32 unk_0x614;
} UnkActor_801D686C; // size 0x618

extern const u32 lbl_804A4958[]; /* vtable */
extern const f32 lbl_8053F0C8;   /* 0.0f */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_801D0F40(void* self);                                               /* base class constructor */
UnkStruct_801D7830* fn_801D6A58(UnkStruct_801D7830* self);                   /* constructor */
UnkStruct_801D789C* fn_801D6A88(UnkStruct_801D789C* self);                   /* constructor */
void fn_801D77B4(void* self);
void fn_801D7874(UnkStruct_801D7830* self);
void fn_801D789C(UnkStruct_801D789C* self);
void fn_801E4B0C(UnkStruct_801E4B0C* self);
void* fn_801E6AB8(void* self);
void* fn_801EB950(void* self);
void fn_80218020(UnkStruct_80218020* self);

static inline UnkStruct_801D789C* getUnk2A8(UnkActor_801D686C* self, u32 index) {
    return &self->unk_0x2A8[index];
}

static inline UnkStruct_801D7830* getUnk308(UnkActor_801D686C* self, u32 index) {
    return &self->unk_0x308[index];
}

static inline void resetEntries(UnkActor_801D686C* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_801D789C(getUnk2A8(self, i));
    }
    for (i = 0; i < 16; i++) {
        fn_801D7874(getUnk308(self, i));
    }
}

UnkActor_801D686C* fn_801D686C(UnkActor_801D686C* self) {
    s32 i;

    fn_801D0F40(self);
    self->vtable = lbl_804A4958;
    fn_80066FFC(self->unk_0x2A8, fn_801D6A88, NULL, sizeof(UnkStruct_801D789C), 4);
    fn_80066FFC(self->unk_0x308, fn_801D6A58, NULL, sizeof(UnkStruct_801D7830), 16);
    fn_80218020(&self->unk_0x448);
    fn_801EB950(self->unk_0x464);
    fn_801D77B4(self->unk_0x4C4);
    fn_801E4B0C(&self->unk_0x52C);
    fn_801E4B0C(&self->unk_0x540);
    fn_801E4B0C(&self->unk_0x554);
    fn_801E6AB8(self->unk_0x568);
    self->unk_0x5B0 = -1;
    self->unk_0x5B4 = 0;
    self->unk_0x5B8 = 0;
    self->unk_0x5BC = lbl_8053F0C8;
    self->unk_0x5C0 = lbl_8053F0C8;
    self->unk_0x5C4 = lbl_8053F0C8;
    self->unk_0x5C8 = lbl_8053F0C8;
    self->unk_0x5CC = 0;
    self->unk_0x5CD = 0;
    self->unk_0x5CE = 0;
    self->unk_0x5CF = 0;
    self->unk_0x5D0 = 0;
    self->unk_0x5D1 = 0;
    self->unk_0x5D2 = 0;
    self->unk_0x5D4 = 0;
    self->unk_0x5D8 = 0;
    self->unk_0x5DC = 0;
    self->unk_0x5E0 = lbl_8053F0C8;
    self->unk_0x5E4 = lbl_8053F0C8;
    self->unk_0x5E8 = 0;
    self->unk_0x5E9 = 0;
    self->unk_0x5EC = lbl_8053F0C8;
    self->unk_0x5F0 = lbl_8053F0C8;
    self->unk_0x5F4 = lbl_8053F0C8;
    self->unk_0x5F8 = lbl_8053F0C8;
    self->unk_0x5FC = 0;
    self->unk_0x600 = lbl_8053F0C8;
    self->unk_0x604 = lbl_8053F0C8;
    self->unk_0x608 = lbl_8053F0C8;
    self->unk_0x60C = lbl_8053F0C8;
    self->unk_0x610 = lbl_8053F0C8;
    self->unk_0x614 = lbl_8053F0C8;

    for (i = 0; i < 4; i++) {
        fn_801D789C(getUnk2A8(self, i));
    }
    resetUnk308(self);
    self->unk_0x448.mOwner = self;
    return self;
}
