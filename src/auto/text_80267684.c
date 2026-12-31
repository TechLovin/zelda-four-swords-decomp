/* Functions from 0x80267684 to 0x80267ECC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C4];
    /* 0x3C4 */ u16 unk_0x3C4; // animation
    /* 0x3C6 */ u8 unk_0x3C6[0x3DC - 0x3C6];
    /* 0x3DC */ s32 unk_0x3DC; // direction
    /* 0x3E0 */ u8 unk_0x3E0[0x3F9 - 0x3E0];
    /* 0x3F9 */ u8 unk_0x3F9;
    /* 0x3FA */ u8 unk_0x3FA;
    /* 0x3FB */ u8 unk_0x3FB;
    /* 0x3FC */ u8 unk_0x3FC;
    /* 0x3FD */ u8 unk_0x3FD;
    /* 0x3FE */ u8 unk_0x3FE[0x403 - 0x3FE];
    /* 0x403 */ u8 unk_0x403;
    /* 0x404 */ u8 unk_0x404[0x458 - 0x404];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0xB84 - 0x459];
    /* 0xB84 */ u8 unk_0xB84;
    /* 0xB85 */ u8 unk_0xB85[0xB9B - 0xB85];
    /* 0xB9B */ u8 unk_0xB9B;
    /* 0xB9C */ u8 unk_0xB9C[0xCF4 - 0xB9C];
    /* 0xCF4 */ s32 unk_0xCF4;
} UnkActor;

void fn_80267684(UnkActor* self) {
    if (self->unk_0x458 == 1) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x262;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x268;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x26E;
        } else {
            self->unk_0x3C4 = 0x274;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0xF1;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0xF9;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x101;
        } else {
            self->unk_0x3C4 = 0x109;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    }
}

void fn_80267748(UnkActor* self) {
    if (self->unk_0xB84 != 0 && self->unk_0x3FB >= 5) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x1D2;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x1D6;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x1DA;
        } else {
            self->unk_0x3C4 = 0x1E1;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x18B;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x191;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x197;
        } else {
            self->unk_0x3C4 = 0x19D;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    }
}

void fn_80267818(UnkActor* self) {
    if (self->unk_0xB9B == 1) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x16B;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x173;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x17B;
        } else {
            self->unk_0x3C4 = 0x183;
        }
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x123;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x12A;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x131;
        } else {
            self->unk_0x3C4 = 0x138;
        }
    }
    self->unk_0x3C4 += self->unk_0x3FB;
}

void fn_802678CC(UnkActor* self) {
    if (self->unk_0x3FB == 1) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x2F6;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x2F9;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x2FC;
        } else {
            self->unk_0x3C4 = 0x2FF;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x2E6;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x2EA;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x2EE;
        } else {
            self->unk_0x3C4 = 0x2F2;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    }
}

void fn_80267990(UnkActor* self) {
    if (self->unk_0x3FB == 1) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x14F;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x152;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x155;
        } else {
            self->unk_0x3C4 = 0x158;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x13F;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x143;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x147;
        } else {
            self->unk_0x3C4 = 0x14B;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    }
}

void fn_80267A54(UnkActor* self) {
    if (self->unk_0x3FB == 0) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 8;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x10;
        } else {
            self->unk_0x3C4 = 0x18;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0xC5;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0xC9;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0xCD;
        } else {
            self->unk_0x3C4 = 0xD4;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    }
}

void fn_80267B18(UnkActor* self) {
    if (self->unk_0xCF4 == 0xD) {
        self->unk_0x3C4 = 0x121;
    } else if (self->unk_0x3FB == 0) {
        self->unk_0x3C4 = self->unk_0x3FD + 0xB7;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0xA7;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0xAB;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0xAF;
        } else {
            self->unk_0x3C4 = 0xB3;
        }
        self->unk_0x3C4 += self->unk_0x3FD;
    }
}

void fn_80267BA8(UnkActor* self) {
    if (self->unk_0x3FB == 1) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x322;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x327;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x32C;
        } else {
            self->unk_0x3C4 = 0x331;
        }
        self->unk_0x3C4 += self->unk_0x3FD;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x36D;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x36F;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x371;
        } else {
            self->unk_0x3C4 = 0x373;
        }
        self->unk_0x3C4 += self->unk_0x3F9;
    }
}

void fn_80267C6C(UnkActor* self) {
    if (self->unk_0x3FD == 1) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x33A;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x33D;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x340;
        } else {
            self->unk_0x3C4 = 0x343;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x346;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x34A;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x34E;
        } else {
            self->unk_0x3C4 = 0x352;
        }
        self->unk_0x3C4 += self->unk_0x3FB;
    }
}

void fn_80267D30(UnkActor* self) {
    if (self->unk_0x3DC == 0) {
        if (self->unk_0x3FB < 8) {
            self->unk_0x3C4 = (u8)((self->unk_0x3FB & 7) + 0x8F);
        } else {
            self->unk_0x3C4 = (u8)(self->unk_0x3FB + 0x8F);
        }
    } else if (self->unk_0x3DC == 1) {
        if (self->unk_0x3FB < 8) {
            self->unk_0x3C4 = (u8)(((self->unk_0x3FB + 4) & 7) + 0x8F);
        } else {
            self->unk_0x3C4 = (u8)(self->unk_0x3FB + 0x93);
        }
    } else if (self->unk_0x3DC == 2) {
        if (self->unk_0x3FB < 8) {
            self->unk_0x3C4 = (u8)(((self->unk_0x3FB + 2) & 7) + 0x8F);
        } else {
            self->unk_0x3C4 = (u8)(self->unk_0x3FB + 0x97);
        }
    } else {
        if (self->unk_0x3FB < 8) {
            self->unk_0x3C4 = (u8)(((self->unk_0x3FB + 6) & 7) + 0x8F);
        } else {
            self->unk_0x3C4 = (u8)(self->unk_0x3FB + 0x9B);
        }
    }
}

void fn_80267E18(UnkActor* self) {
    if (self->unk_0x403 >= 0xA8) {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x6F;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x77;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x7F;
        } else {
            self->unk_0x3C4 = 0x87;
        }
    } else {
        if (self->unk_0x3DC == 0) {
            self->unk_0x3C4 = 0x43;
        } else if (self->unk_0x3DC == 1) {
            self->unk_0x3C4 = 0x4B;
        } else if (self->unk_0x3DC == 2) {
            self->unk_0x3C4 = 0x53;
        } else {
            self->unk_0x3C4 = 0x61;
        }
    }
    self->unk_0x3C4 += self->unk_0x3F9;
}

