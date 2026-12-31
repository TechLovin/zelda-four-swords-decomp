// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkClass_801C573C UnkClass_801C573C;

struct UnkClass_801C573C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x354];         /* base class, built by fn_801D1974 */
    /* 0x358 */ u8 unk_0x358[0x194];         /* built by fn_802142A8 */
    /* 0x4EC */ u8 unk_0x4EC[0x34];          /* built by fn_802150B8, destroyed by dtor_80214F9C */
    /* 0x520 */ UnkClass_801C573C* unk_0x520; /* probably the end of the member at 0x4EC */
    /* 0x524 */ void* unk_0x524;             /* JAISoundHandle */
    /* 0x528 */ UnkClass_801C573C* unk_0x528; /* start of the member built by fn_80217128 */
    /* 0x52C */ u8 unk_0x52C[0x14];
    /* 0x540 */ UnkClass_801C573C* unk_0x540; /* start of the member built by fn_80218A8C */
    /* 0x544 */ u8 unk_0x544[0x4];
    /* 0x548 */ u8 unk_0x548[0x8];           /* built by fn_80215578 */
    /* 0x550 */ u8 unk_0x550[0xC];           /* built by fn_80217484 */
    /* 0x55C */ u8 unk_0x55C;
    /* 0x55D */ u8 unk_0x55D;
    /* 0x55E */ u8 unk_0x55E;
    /* 0x560 */ s32 unk_0x560;
    /* 0x564 */ s32 unk_0x564;
    /* 0x568 */ s32 unk_0x568;
    /* 0x56C */ s32 unk_0x56C;
    /* 0x570 */ Vec3f unk_0x570;
    /* 0x57C */ s32 unk_0x57C;
    /* 0x580 */ Vec3f unk_0x580;
    /* 0x58C */ s32 unk_0x58C;
    /* 0x590 */ s32 unk_0x590; // target index
    /* 0x594 */ u8 unk_0x594;  // times animation 2 has finished
    /* 0x595 */ u8 unk_0x595;
    /* 0x596 */ u8 unk_0x596;
    /* 0x597 */ u8 unk_0x597;
    /* 0x598 */ u8 unk_0x598;
    /* 0x599 */ u8 unk_0x599;
    /* 0x59A */ u8 unk_0x59A;
    /* 0x59B */ u8 unk_0x59B;
    /* 0x59C */ u8 unk_0x59C;
    /* 0x59E */ u16 unk_0x59E;
    /* 0x5A0 */ u16 unk_0x5A0;
    /* 0x5A2 */ u16 unk_0x5A2;
    /* 0x5A4 */ f32 unk_0x5A4;
    /* 0x5A8 */ f32 unk_0x5A8;
    /* 0x5AC */ f32 unk_0x5AC;
    /* 0x5B0 */ f32 unk_0x5B0;
};

extern u8 lbl_804A43E8[]; /* vtable */
extern const u16 lbl_8046A748[20];
extern const f32 lbl_8053EE08; /* 0.0f */

void* fn_801D1974(void* self); /* base class constructor */
void fn_802142A8(void* self);
void* fn_802150B8(void* self);
void* fn_80215864(void* self); /* JAISoundHandle constructor */
void fn_80217128(void* self);
void* fn_80218A8C(void* self);
void fn_80215578(void* self);
void fn_80217484(void* self);

UnkClass_801C573C* fn_801C573C(UnkClass_801C573C* self) {
    fn_801D1974(self);
    self->vtable = lbl_804A43E8;
    fn_802142A8(self->unk_0x358);
    fn_802150B8(self->unk_0x4EC);
    fn_80215864(&self->unk_0x524);
    fn_80217128(&self->unk_0x528);
    fn_80218A8C(&self->unk_0x540);
    fn_80215578(self->unk_0x548);
    fn_80217484(self->unk_0x550);
    self->unk_0x55C = 0;
    self->unk_0x55D = 0;
    self->unk_0x55E = 0;
    self->unk_0x560 = 4;
    self->unk_0x564 = 0;
    self->unk_0x568 = lbl_8046A748[0];
    self->unk_0x56C = 0;
    self->unk_0x570.x = lbl_8053EE08;
    self->unk_0x570.y = lbl_8053EE08;
    self->unk_0x570.z = lbl_8053EE08;
    self->unk_0x57C = 0;
    self->unk_0x580.x = lbl_8053EE08;
    self->unk_0x580.y = lbl_8053EE08;
    self->unk_0x580.z = lbl_8053EE08;
    self->unk_0x58C = 0;
    self->unk_0x590 = -1;
    self->unk_0x594 = 0;
    self->unk_0x595 = 0;
    self->unk_0x596 = 0;
    self->unk_0x597 = 0;
    self->unk_0x598 = 0;
    self->unk_0x599 = 0;
    self->unk_0x59A = 0;
    self->unk_0x59B = 0;
    self->unk_0x59C = 0;
    self->unk_0x59E = 0;
    self->unk_0x5A0 = 0;
    self->unk_0x5A2 = 0;
    self->unk_0x5A4 = lbl_8053EE08;
    self->unk_0x5A8 = lbl_8053EE08;
    self->unk_0x5AC = lbl_8053EE08;
    self->unk_0x5B0 = lbl_8053EE08;
    self->unk_0x520 = self;
    self->unk_0x528 = self;
    self->unk_0x540 = self;
    return self;
}
