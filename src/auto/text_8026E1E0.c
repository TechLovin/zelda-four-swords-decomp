// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8026E1E0(void *arg0) {
    u8 fn_8023EAC4(s32);
    u8 fn_80240670(void *);
    u8 fn_802412A4(void *);
    u8 fn_80241478(void *);
    f32 fn_8024712C();
    f32 fn_80247330();
    u8 fn_80250090(void *);
    extern f32 lbl_80540228;
    void *temp_r3;

    if ((fn_80240670(M2C_FIELD(arg0, void **, 4)) != 0) && ((fn_802412A4(M2C_FIELD(arg0, void **, 4)) != 0) || ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x1218) > 0))) {
        M2C_FIELD(arg0, s32 *, 0xA0) = 0;
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (fn_8023EAC4(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 4)) != 0) {
        M2C_FIELD(arg0, s32 *, 0xA0) = 0;
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 4);
    if (M2C_FIELD(temp_r3, f32 *, 0x10) > lbl_80540228) {
        M2C_FIELD(arg0, s32 *, 0xA0) = 0;
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x38) == 1) && ((s32) M2C_FIELD(temp_r3, s32 *, 0x3DC) == 0) && (fn_80247330() > lbl_80540228)) {
        M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (M2C_FIELD(arg0, s32 *, 0xA0) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) > 0x14) {
            M2C_FIELD(arg0, s32 *, 0xA0) = 0x14;
        }
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x39) == 1) && ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x3DC) == 1) && (fn_80247330() < lbl_80540228)) {
        M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (M2C_FIELD(arg0, s32 *, 0xA0) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) > 0x14) {
            M2C_FIELD(arg0, s32 *, 0xA0) = 0x14;
        }
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x3A) == 1) && ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x3DC) == 2) && (fn_8024712C() < lbl_80540228)) {
        M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (M2C_FIELD(arg0, s32 *, 0xA0) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) > 0x14) {
            M2C_FIELD(arg0, s32 *, 0xA0) = 0x14;
        }
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0x3B) == 1) && ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x3DC) == 3) && (fn_8024712C() > lbl_80540228)) {
        M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (M2C_FIELD(arg0, s32 *, 0xA0) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA0) > 0x14) {
            M2C_FIELD(arg0, s32 *, 0xA0) = 0x14;
        }
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (fn_80250090(M2C_FIELD(arg0, void **, 4)) != 0) {
        M2C_FIELD(arg0, s32 *, 0xA0) = 0x14;
        M2C_FIELD(arg0, s32 *, 0xA4) = 0;
        return;
    }
    if (fn_80241478(M2C_FIELD(arg0, void **, 4)) == 0) {
        M2C_FIELD(arg0, s32 *, 0xA4) = (s32) (M2C_FIELD(arg0, s32 *, 0xA4) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA4) >= 5) {
            M2C_FIELD(arg0, s32 *, 0xA4) = 5;
            M2C_FIELD(arg0, s32 *, 0xA0) = 0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0xD94) = -1;
            M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0xD9C) = -1;
            M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0xD98) = 0;
        }
    }
}
