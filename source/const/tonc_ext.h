#ifndef FNAF_ADVANCE_TONC_EXT_H
#define FNAF_ADVANCE_TONC_EXT_H

#define BLD_EY_SHIFT 0

#define REG_BGHOFS(n) *(vu16*)(REG_BASE+0x0010+((n)*4))
#define REG_BGVOFS(n) *(vu16*)(REG_BASE+0x0012+((n)*4))

#endif //FNAF_ADVANCE_TONC_EXT_H
