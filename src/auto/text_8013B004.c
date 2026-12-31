// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8013B004(void *arg0, s32 *arg1) {
    M2C_UNK fn_8005A464(M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005AD7C();
    M2C_UNK fn_8005ADB4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005B93C(M2C_UNK);
    M2C_UNK fn_8005C24C(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005C46C(M2C_UNK);
    M2C_UNK fn_8005D3C8(M2C_UNK);
    M2C_UNK fn_8005D404(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005E8B8(M2C_UNK);
    M2C_UNK fn_8005E8DC(M2C_UNK);
    M2C_UNK fn_8005EA6C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EAB0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EAF4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EB5C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EBC4(M2C_UNK, s32 *);
    M2C_UNK fn_8005EDE8(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EEB0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005EF80(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005F11C(M2C_UNK);
    M2C_UNK fn_8005F48C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005F4E0(M2C_UNK);
    M2C_UNK fn_8005F50C(M2C_UNK);
    M2C_UNK fn_8005F538(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK fn_8005F56C(M2C_UNK);
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;

    fn_8005AD7C();
    fn_8005A464(9, 1);
    fn_8005ADB4(0, 9, 0, 4, 0);
    fn_8005D404(4, 0, 0, 0, 0, 0, 2);
    fn_8005D3C8(1);
    fn_8005B93C(0);
    sp8 = *arg1;
    fn_8005EBC4(1, &sp8);
    fn_8005EF80(0, 0xFF, 0xFF, 0xFF);
    fn_8005EA6C(0, 0xF, 0xF, 0xF, 2);
    fn_8005EAB0(0, 7, 7, 7, 1);
    fn_8005EAF4(0, 0, 0, 0, 1, 0);
    fn_8005EB5C(0, 0, 0, 0, 1, 0);
    fn_8005EDE8(0, 0, 0);
    fn_8005E8DC(0);
    fn_8005F11C(1);
    fn_8005E8B8(0);
    fn_8005F48C(1, 4, 5, 0xF);
    fn_8005F538(0, 3, 0);
    fn_8005F56C(0);
    fn_8005EEB0(4, 0, 0, 7, 0);
    fn_8005F4E0(1);
    fn_8005F50C(0);
    fn_8005C46C(0);
    fn_8005C24C(0x80, 0, 4);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0);
    temp_f2 = M2C_FIELD(arg0, f32 *, 4);
    *(f32 *)0xCC008000 = temp_f1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 8);
    *(f32 *)0xCC008000 = temp_f2;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xC);
    *(f32 *)0xCC008000 = temp_f0;
    *(f32 *)0xCC008000 = temp_f2;
    *(f32 *)0xCC008000 = temp_f0;
    *(f32 *)0xCC008000 = temp_f3;
    *(f32 *)0xCC008000 = temp_f1;
    *(f32 *)0xCC008000 = temp_f3;
}
