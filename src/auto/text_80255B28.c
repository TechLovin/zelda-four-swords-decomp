// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct UnkPlayer;
class UnkSound_8045B46C;
class UnkClass_8030BDF8;
class UnkClass_8026F9E8;

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; /* size = 0xC */

struct UnkEntry_8018E890 {
    /* 0x00 */ u8 unk_0x00[0x10];
}; /* size = 0x10 */

/* JPA emitter callback */
struct UnkCallback_80214F9C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0xC];
    /* 0x10 */ u8 unk_0x10;
}; /* size = 0x14 */

struct UnkCallback_8013C5C8 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x8];
    /* 0x0C */ s32 unk_0x0C;
}; /* size = 0x10 */

extern "C" {
extern void* lbl_80498978[]; /* base vtable of UnkCallback_8013C5C8 */
extern void* lbl_8049C178[]; /* base vtable of UnkCallback_80214F9C */
extern void* lbl_8049F140[];
extern void* lbl_804A64A8[];
extern void* lbl_804A6F38[]; /* UnkPlayer vtable */
extern const f32 lbl_80540034; /* 0.0f */

void fn_8003B2CC(void);                                                      /* empty Vec3 constructor */
void fn_8018E890(void);                                                      /* empty constructor */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
UnkSound_8045B46C* fn_8045B46C(UnkSound_8045B46C* self, s8 index, const Vec3f* pos, s32 arg3, s32 arg4);
UnkClass_8030BDF8* fn_8030BDF8(UnkClass_8030BDF8* self);
UnkClass_8026F9E8* fn_8026F9E8(UnkClass_8026F9E8* self, UnkPlayer* player);
}

class UnkSound_8045B46C {
public:
    UnkSound_8045B46C(s8 index, const Vec3f* pos, s32 arg3, s32 arg4) { fn_8045B46C(this, index, pos, arg3, arg4); }

    /* 0x00 */ u8 unk_0x00[0x60];
}; /* size = 0x60 */

class UnkClass_8030BDF8 {
public:
    UnkClass_8030BDF8() { fn_8030BDF8(this); }

    /* 0x000 */ u8 unk_0x000[0x2C0];
}; /* size = 0x2C0 */

class UnkClass_8026F9E8 {
public:
    UnkClass_8026F9E8(UnkPlayer* player) { fn_8026F9E8(this, player); }

    /* 0x00 */ u8 unk_0x00[0xC0];
}; /* size = 0xC0 */

struct UnkPlayer {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x0008[0x38 - 0x8];
    /* 0x0038 */ Vec3f unk_0x0038[49];
    /* 0x0284 */ u8 unk_0x0284[0x4E0 - 0x284];
    /* 0x04E0 */ UnkEntry_8018E890 unk_0x04E0[3];
    /* 0x0510 */ UnkEntry_8018E890 unk_0x0510[3];
    /* 0x0540 */ u8 unk_0x0540[0x550 - 0x540];
    /* 0x0550 */ UnkEntry_8018E890 unk_0x0550[3];
    /* 0x0580 */ u8 unk_0x0580[0x5FC - 0x580];
    /* 0x05FC */ UnkEntry_8018E890 unk_0x05FC[80];
    /* 0x0AFC */ u8 unk_0x0AFC[0xBEC - 0xAFC];
    /* 0x0BEC */ UnkClass_8030BDF8* unk_0x0BEC;
    /* 0x0BF0 */ UnkClass_8026F9E8* unk_0x0BF0;
    /* 0x0BF4 */ u8 unk_0x0BF4[0xCAC - 0xBF4];
    /* 0x0CAC */ u8 unk_0x0CAC;
    /* 0x0CAD */ u8 unk_0x0CAD[0x1250 - 0xCAD];
    /* 0x1250 */ UnkSound_8045B46C* unk_0x1250;
    /* 0x1254 */ UnkSound_8045B46C* unk_0x1254;
    /* 0x1258 */ Vec3f unk_0x1258;
    /* 0x1264 */ u8 unk_0x1264[0x1278 - 0x1264];
    /* 0x1278 */ UnkCallback_80214F9C unk_0x1278;
    /* 0x128C */ u8 unk_0x128C[0x1290 - 0x128C];
    /* 0x1290 */ UnkCallback_80214F9C unk_0x1290;
    /* 0x12A4 */ u8 unk_0x12A4[0x12D0 - 0x12A4];
    /* 0x12D0 */ UnkCallback_80214F9C unk_0x12D0;
    /* 0x12E4 */ u8 unk_0x12E4[0x12E8 - 0x12E4];
    /* 0x12E8 */ UnkCallback_80214F9C unk_0x12E8;
    /* 0x12FC */ u8 unk_0x12FC[0x130C - 0x12FC];
    /* 0x130C */ UnkCallback_80214F9C unk_0x130C;
    /* 0x1320 */ u8 unk_0x1320[0x1330 - 0x1320];
    /* 0x1330 */ UnkCallback_80214F9C unk_0x1330;
    /* 0x1344 */ u8 unk_0x1344[0x1398 - 0x1344];
    /* 0x1398 */ UnkCallback_8013C5C8 unk_0x1398;
    /* 0x13A8 */ UnkCallback_8013C5C8 unk_0x13A8;
    /* 0x13B8 */ u8 unk_0x13B8[0x13BC - 0x13B8];
}; /* size = 0x13BC */

static inline void UnkCallback_80214F9C_ct(UnkCallback_80214F9C* self) {
    self->vtable = lbl_8049C178;
    self->vtable = lbl_804A64A8;
    self->unk_0x10 = 0;
}

static inline void UnkCallback_8013C5C8_ct(UnkCallback_8013C5C8* self) {
    self->vtable = lbl_80498978;
    self->vtable = lbl_8049F140;
    self->unk_0x0C = 0;
}

/* constructor */
extern "C" UnkPlayer* fn_80255B28(UnkPlayer* self, s32 index) {
    self->vtable = lbl_804A6F38;
    fn_80066FFC(self->unk_0x0038, (void*)fn_8003B2CC, NULL, sizeof(Vec3f), 49);
    fn_80066FFC(self->unk_0x04E0, (void*)fn_8018E890, NULL, sizeof(UnkEntry_8018E890), 3);
    fn_80066FFC(self->unk_0x0510, (void*)fn_8018E890, NULL, sizeof(UnkEntry_8018E890), 3);
    fn_80066FFC(self->unk_0x0550, (void*)fn_8018E890, NULL, sizeof(UnkEntry_8018E890), 3);
    fn_80066FFC(self->unk_0x05FC, (void*)fn_8018E890, NULL, sizeof(UnkEntry_8018E890), 80);
    UnkCallback_80214F9C_ct(&self->unk_0x1278);
    UnkCallback_80214F9C_ct(&self->unk_0x1290);
    UnkCallback_80214F9C_ct(&self->unk_0x12D0);
    UnkCallback_80214F9C_ct(&self->unk_0x12E8);
    UnkCallback_80214F9C_ct(&self->unk_0x130C);
    UnkCallback_80214F9C_ct(&self->unk_0x1330);
    UnkCallback_8013C5C8_ct(&self->unk_0x1398);
    UnkCallback_8013C5C8_ct(&self->unk_0x13A8);
    self->mIndex = index;
    self->unk_0x1258.x = lbl_80540034;
    self->unk_0x1258.y = lbl_80540034;
    self->unk_0x1258.z = lbl_80540034;
    self->unk_0x1250 = new UnkSound_8045B46C(index, &self->unk_0x1258, 0, 8);
    self->unk_0x1254 = new UnkSound_8045B46C(index, 0, 0, 8);
    self->unk_0x0BEC = new UnkClass_8030BDF8();
    self->unk_0x0BF0 = new UnkClass_8026F9E8(self);
    self->unk_0x0CAC = 0;
    return self;
}

#pragma cplusplus reset
#pragma exceptions reset
