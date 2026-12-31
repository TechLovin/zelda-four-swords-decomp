// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

u32 fn_80257DB4(void *arg0) {
    u8 fn_80230188();
    M2C_UNK fn_80240644(void *);
    u8 fn_80240808();
    u8 fn_80240B5C(void *);
    u8 fn_80240B70(void *);
    u8 fn_80240B84(void *);
    u8 fn_80240D64(void *);
    u8 fn_80240DAC(void *);
    u8 fn_802411C4(void *);
    u8 fn_80241230(void *);
    u8 fn_802412A4(void *);
    u8 fn_802412C4(void *);
    u8 fn_802413E8(void *);
    s32 fn_802416C4(void *);
    u8 fn_8024BBB0(void *);
    u8 fn_8024C448(void *);
    u8 fn_80250D30(void *);
    u8 fn_8025F448(void *);
    u8 fn_8025F684(void *);
    u8 fn_8026FCB0(void *);
    u8 fn_80270A8C(void *);
    extern f32 lbl_805400C4;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1174) != 0) {
        return 0U;
    }
    if (fn_80240808() != 0) {
        fn_80240644(arg0);
        if (fn_80230188() != 0) {
            return 0U;
        }
    }
    if (fn_802413E8(arg0) != 0) {
        return 0U;
    }
    if (fn_80270A8C(arg0) != 0) {
        return 0U;
    }
    if ((fn_8025F684(arg0) != 0) && (fn_802416C4(arg0) != 7)) {
        return 0U;
    }
    if (fn_8025F448(arg0) != 0) {
        return 0U;
    }
    if (fn_802412A4(arg0) != 0) {
        return 0U;
    }
    if (fn_8024C448(arg0) != 0) {
        return 0U;
    }
    if (fn_80241230(arg0) != 0) {
        return 0U;
    }
    if (fn_80250D30(arg0) != 0) {
        return 0U;
    }
    if (fn_802411C4(arg0) != 0) {
        return 0U;
    }
    if (fn_80240B70(arg0) != 0) {
        return 0U;
    }
    if (fn_80240B5C(arg0) != 0) {
        return 0U;
    }
    if (fn_80240B84(arg0) != 0) {
        return 0U;
    }
    if (fn_8024BBB0(arg0) != 0) {
        return 0U;
    }
    if (fn_80240D64(arg0) != 0) {
        return 0U;
    }
    if (fn_80240DAC(arg0) != 0) {
        return 0U;
    }
    if (M2C_FIELD(arg0, f32 *, 0x10) > lbl_805400C4) {
        return 0U;
    }
    if (fn_8026FCB0(arg0) != 0) {
        return 0U;
    }
    if (fn_802412C4(arg0) != 0) {
        return 0U;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xD74) != 0) {
        return 0U;
    }
    return (u32) M2C_FIELD(arg0, u32 *, 0xD3C) >> 0x1FU;
}
