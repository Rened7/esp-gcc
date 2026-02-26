/* Definitions of Tensilica's Xtensa target machine for GNU compiler.
Copyright (C) 2001-2025 Free Software Foundation, Inc.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation; either version 3, or (at your option) any later
version.

GCC is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with GCC; see the file COPYING3.  If not see
<http://www.gnu.org/licenses/>.  */

#ifndef XTENSA_ESP32_S3_H
#define XTENSA_ESP32_S3_H

#define TARGET_ESP32S3    1
#define TARGET_CP0 (target_flags & MASK_CP0_FPU)
#define TARGET_CP3 (target_flags & MASK_CP3_AI)

#define TARGET_EE_SIMD (TARGET_ESP32S3 && TARGET_CP3)

/* Width of a QR vector register.  */
#define UNITS_PER_QRREG 16

#undef REG_CLASS_NAMES
#define REG_CLASS_NAMES {                 \
  "NO_REGS",                              \
  "BR_REGS",                              \
  "FP_REGS",                              \
  "ACC_REG",                              \
  "SP_REG",                               \
  "ISC_REGS",                             \
  "RL_REGS",                              \
  "GR_REGS",                              \
  "AR_REGS",                              \
  "QR_REGS",                              \
  "ALL_REGS"                              \
}

/* 2. Update the bitmasks to include EXT_REGS */
#undef REG_CLASS_CONTENTS
#define REG_CLASS_CONTENTS { \
  { 0x00000000, 0x00000000 }, /* NO_REGS */ \
  { 0x00040000, 0x00000000 }, /* BR_REGS */ \
  { 0xfff80000, 0x00000007 }, /* FP_REGS */ \
  { 0x00000000, 0x00000008 }, /* ACC_REG */ \
  { 0x00000002, 0x00000000 }, /* SP_REG */ \
  { 0x000001fc, 0x00000000 }, /* ISC_REGS */ \
  { 0x0000fffd, 0x00000000 }, /* RL_REGS */ \
  { 0x0000fffd, 0x00000000 }, /* GR_REGS */ \
  { 0x0003ffff, 0x00000000 }, /* AR_REGS */ \
  { 0x00000000, 0x00000ff0 }, /* QR_REGS (Bits 36-43) */ \
  { 0xffffffff, 0xffffffff }  /* ALL_REGS (0-63) */ \
}

#undef FIXED_REGISTERS
#define FIXED_REGISTERS { \
  1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
  1, 1, 0, \
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, \
  0, \
  0, 0, 0, 0, 0, 0, 0, 0, /* q0-q7: Not fixed */ \
  1, 1,                   /* accx: Fixed */ \
  1, 1, 1, 1, 1,          /* qacc_h: Fixed */ \
  1, 1, 1, 1, 1,          /* qacc_l: Fixed */ \
  1, 1, 1, 1, 1, 1, 1, 1  /* sar, sar_byte, fft, ua, gpio: Fixed */ \
}

#undef CALL_REALLY_USED_REGISTERS
#define CALL_REALLY_USED_REGISTERS { \
  1, 0, 4, 4, 4, 4, 4, 4, 1, 1, 1, 1, 2, 2, 2, 2, \
  0, 0, 1, \
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, \
  1, \
/* All SIMD/DSP registers are caller-saved */ \
  1, 1, 1, 1, 1, 1, 1, 1, /* q0-q7 */ \
  1, 1,                   /* accx */ \
  1, 1, 1, 1, 1,          /* qacc_h */ \
  1, 1, 1, 1, 1,          /* qacc_l */ \
  1, 1, 1, 1, 1, 1, 1, 1  /* Special Regs */ \
}

#undef REG_ALLOC_ORDER
#define REG_ALLOC_ORDER { \
  8,  9, 10, 11, 12, 13, 14, 15,  7,  6,  5,  4,  3,  2, \
  18, \
  19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, \
  0,  1, 16, 17, \
  35, \
  /* Add new q registers first for SIMD performance */ \
  36, 37, 38, 39, 40, 41, 42, 43, \
  /* Special registers*/ \
  44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63 \
}

/* 8 Extended (QR) registers */
#define QR_REG_FIRST 36
#define QR_REG_LAST  43
#define QR_REG_NUM   (QR_REG_LAST - QR_REG_FIRST + 1)

/* Update the predicate macro */
#define QR_REG_P(REGNO) ((unsigned) ((REGNO) - QR_REG_FIRST) < QR_REG_NUM)

#define ACCX_0_REG       44
#define ACCX_1_REG       45
#define QACC_H_FIRST     46
#define QACC_H_LAST      50
#define QACC_L_FIRST     51
#define QACC_L_LAST      55
#define SAR_REG          56
#define SAR_BYTE_REG     57
#define FFT_BW_REG       58
#define UA_STATE_FIRST   59
#define UA_STATE_LAST    62
#define GPIO_REG         63

#undef FIRST_PSEUDO_REGISTER
#define FIRST_PSEUDO_REGISTER 64

#undef REGISTER_NAMES
#define REGISTER_NAMES { \
  "a0",   "sp",   "a2",   "a3",   "a4",   "a5",   "a6",   "a7",        \
  "a8",   "a9",   "a10",  "a11",  "a12",  "a13",  "a14",  "a15",       \
  "fp",   "argp", "b0",                                                \
  "f0",   "f1",   "f2",   "f3",   "f4",   "f5",   "f6",   "f7",        \
  "f8",   "f9",   "f10",  "f11",  "f12",  "f13",  "f14",  "f15",       \
  "acc",                                                               \
  /* ESP32-S3 PIE Registers added from regmap */                       \
  /* 128-bit Vector Registers */                                       \
  "q0", "q1", "q2", "q3", "q4", "q5", "q6", "q7",                      \
  "accx_0", "accx_1",                                                  \
  "qacc_h_0", "qacc_h_1", "qacc_h_2", "qacc_h_3", "qacc_h_4",          \
  "qacc_l_0", "qacc_l_1", "qacc_l_2", "qacc_l_3", "qacc_l_4",          \
  "sar", "sar_byte", "fft_bw", "ua0", "ua1", "ua2", "ua3", "gpio"      \
}

#undef FUNCTION_ARG_REGNO_P
#define FUNCTION_ARG_REGNO_P(N) \
  (IN_RANGE ((N), GP_OUTGOING_ARG_FIRST, GP_OUTGOING_ARG_LAST) \
      || (TARGET_EE_SIMD && IN_RANGE ((N), QR_REG_FIRST, QR_REG_FIRST + 3)) \
      || (TARGET_HARD_FLOAT && IN_RANGE ((N), FP_REG_FIRST, FP_REG_FIRST + 3)))

#undef DATA_ALIGNMENT
#define DATA_ALIGNMENT(TYPE, ALIGN) \
  (known_eq (GET_MODE_SIZE (TYPE_MODE (TYPE)), 16) ? MAX (ALIGN, 128) : \
    (!optimize_size && (((ALIGN) < BITS_PER_WORD) \
        && (TREE_CODE (TYPE) == ARRAY_TYPE \
        || TREE_CODE (TYPE) == UNION_TYPE \
        || TREE_CODE (TYPE) == RECORD_TYPE)) ? BITS_PER_WORD : (ALIGN)))

#undef JUMP_TABLES_IN_TEXT_SECTION
#define JUMP_TABLES_IN_TEXT_SECTION 1

#define HAVE_POST_MODIFY_DISP 1  /* For IP (Immediate Pointer) */
#define HAVE_POST_MODIFY_REG  1  /* For XP (Index/Register Pointer) */

#endif /* XTENSA_ESP32_S3_H */
