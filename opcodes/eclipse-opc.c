/* Opcodes support for the DG Eclipse/Nova processors.
   Copyright (C) 2026 Free Software Foundation, Inc.
   Contributed by Mikael Pettersson <mikpelinux@gmail.com>.

   This file is part of the GNU opcodes library.

   This library is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3, or (at your option)
   any later version.

   It is distributed in the hope that it will be useful, but WITHOUT
   ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
   or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public
   License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; see the file COPYING3.  If not,
   see <http://www.gnu.org/licenses/>.  */

#include "sysdep.h"
#include "opcode/eclipse.h"

/* References:
 * 014-000631 Programmer's Reference Series NOVA Line Computers, Rev. 01, July 1979.
 * 014-000642 ECLIPSE S/140 Programmer's Reference, Rev. 04, September 1986.
 * 014-000689 ECLIPSE S/280 Assembly Language Programming, Rev. 00, February 1983.
 * 014-000716 NOVA 4 Programmer's Reference Manual, Rev. 01, July 1980.
 * 015-000050 Programmer's Reference microNOVA Computers, Rev. 00, February 1976.
 */
const struct eclipse_insn eclipse_insns[] =
{
  { "adc",   IFMT_AC2, 0x8400, ISA_ALL, 0 },		/* Add Complement: ADC[c][sh][#] acs,acd[,skip] */
  { "add",   IFMT_AC2, 0x8600, ISA_ALL, 0 },		/* Add: ADD[c][sh][#] acs,acd[,skip] */
  { "addi",  IFMT_ACIX, 0xE7F8, ISA_ECLIPSE, 0 },	/* Extended Add Immediate: ADDI imm16,ac */
  { "adi",   IFMT_ACI4, 0x8008, ISA_ECLIPSE, 0 },	/* Add Immediate: ADI n4,ac */
  { "anc",   IFMT_AC2NC, 0x8188, ISA_ECLIPSE, 0 },	/* AND With Complemented Source: ANC acs,acd */
  { "and",   IFMT_AC2, 0x8700, ISA_ALL, 0 },		/* AND: AND[c][sh][#] acs,acd[,skip] */
  { "andi",  IFMT_ACIX, 0xC7F8, ISA_ECLIPSE, 0 },	/* AND Immediate: ANDI imm16,ac */
  { "bam",   IFMT_NONE, 0x97C8, ISA_ECLIPSE, 0 },	/* Block Add and Move: BAM */
  { "blm",   IFMT_NONE, 0xB7C8, ISA_ECLIPSE, 0 },	/* Block Mode: BLM */
  { "bto",   IFMT_AC2NC, 0x8408, ISA_ECLIPSE, 0 },	/* Set Bit To One: BTO acs,acd */
  { "btz",   IFMT_AC2NC, 0x8448, ISA_ECLIPSE, 0 },	/* Set Bit To Zero: BTZ acs,acd */
  { "clm",   IFMT_AC2CLM, 0x84F8, ISA_ECLIPSE, 0 },	/* Compare To Limits: CLM acs,acd */
  { "cmp",   IFMT_NONE, 0xDFA8, ISA_ECLIPSE, 0 },	/* Character Compare: CMP */
  { "cmt",   IFMT_NONE, 0xEFA8, ISA_ECLIPSE, 0 },	/* Character Move Until True: CMT */
  { "cmv",   IFMT_NONE, 0xD7A8, ISA_ECLIPSE, 0 },	/* Character Move: CMV */
  { "cob",   IFMT_AC2NC, 0x8588, ISA_ECLIPSE, 0 },	/* Count Bits: COB acs,acd */
  { "com",   IFMT_AC2, 0x8000, ISA_ALL, 0 },		/* Complement: COM[c][sh][#] acs,acd[,skip] */
  { "ctr",   IFMT_NONE, 0xE7A8, ISA_ECLIPSE, 0 },	/* Character Translate: CTR */
  { "dad",   IFMT_AC2NC, 0x8088, ISA_ECLIPSE, 0 },	/* Decimal Add: DAD acs,acd */
  { "dhxl",  IFMT_ACI4, 0x8388, ISA_ECLIPSE, 0 },	/* Double Hex Shift Left: DHXL n4,ac */
  { "dhxr",  IFMT_ACI4, 0x83C8, ISA_ECLIPSE, 0 },	/* Double Hex Shift Right: DHXR n4,ac */
  { "div",   IFMT_NONE, 0xD7C8, ISA_ECLIPSE, 0 },	/* Unsigned Divide: DIV */
  { "div",   IFMT_NONE, 0x7641, ISA_NOVA, 0 },		/* Unsigned Divide: DIV or DOCS 2,MDV */
  { "divs",  IFMT_NONE, 0xDFC8, ISA_ECLIPSE, 0 },	/* Signed Divide: DIVS */
  { "divs",  IFMT_NONE, 0x7E01, ISA_NOVA4, 0 },		/* Signed Divide: DIVS or DOC 3,MDV */
  { "divx",  IFMT_NONE, 0xBFC8, ISA_ECLIPSE, 0 },	/* Sign Extend and Divide: DIVX */
  { "dlsh",  IFMT_AC2NC, 0x82C8, ISA_ECLIPSE, 0 },	/* Double Logical Shift: DLSH acs,acd */
  { "dsb",   IFMT_AC2NC, 0x80C8, ISA_ECLIPSE, 0 },	/* Decimal Subtract: DSB acs,acd */
  { "dspa",  IFMT_ACEAX, 0xC478, ISA_ECLIPSE, 0 },	/* Dispatch: DSPA ac,[@]disp15[,index] */
  { "dsz",   IFMT_EA, 0x1800, ISA_ALL, 0 },		/* Decrement And Skip If Zero: DSZ [@]disp8[,index] */
  { "edsz",  IFMT_EAX, 0x9C38, ISA_ECLIPSE, 0 },	/* Extended Decrement and Skip if Zero: EDSZ [@]disp15[,index] */
  { "eisz",  IFMT_EAX, 0x9438, ISA_ECLIPSE, 0 },	/* Extended Increment And Skip If Zero: EISZ [@]disp15[,index] */
  { "ejmp",  IFMT_EAX, 0x8438, ISA_ECLIPSE, 0 },	/* Extended Jump: EJMP [@]disp15[,index] */
  { "ejsr",  IFMT_EAX, 0x8C38, ISA_ECLIPSE, 0 },	/* Extended Jump To Subroutine: EJSR [@]disp15[,index] */
  { "elda",  IFMT_ACEAX, 0xA438, ISA_ECLIPSE, 0 },	/* Extended Load Accumulator: ELDA ac,[@]disp15[,index] */
  { "eldb",  IFMT_ACEAXNI, 0x8478, ISA_ECLIPSE, 0 },	/* Extended Load Byte: ELDB ac,disp16[,index] */
  { "elef",  IFMT_ACEAX, 0xE438, ISA_ECLIPSE, 0 },	/* Extended Load Effective Address: ELEF ac,[@]disp15[,index] */
  { "esta",  IFMT_ACEAX, 0xC438, ISA_ECLIPSE, 0 },	/* Extended Store Accumulator: ESTA ac,[@]disp15[,index] */
  { "estb",  IFMT_ACEAXNI, 0xA478, ISA_ECLIPSE, 0 },	/* Extended Store Byte: ESTB ac,disp16[,index] */
  { "fab",   IFMT_AC, 0xC628, ISA_ECLIPSE, 0 },		/* Absolute Value: FAB fpac */
  { "fad",   IFMT_AC2NC, 0x8068, ISA_ECLIPSE, 0 },	/* Add Double (FPAC to FPAC): FAD facs,facd */
  { "famd",  IFMT_ACEAXF, 0x8268, ISA_ECLIPSE, 0 },	/* Add Double (Memory to FPAC): FAMD fpac,[@]disp15[,index] */
  { "fams",  IFMT_ACEAXF, 0x8228, ISA_ECLIPSE, 0 },	/* Add Single (Memory to FPAC): FAMS fpac,[@]disp15[,index] */
  { "fas",   IFMT_AC2NC, 0x8028, ISA_ECLIPSE, 0 },	/* Add Single (FPAC to FPAC): FAS facs,facd */
  { "fcle",  IFMT_NONE, 0xD6E8, ISA_ECLIPSE, 0 },	/* Clear Errors: FCLE */
  { "fcmp",  IFMT_AC2NC, 0x8728, ISA_ECLIPSE, 0 },	/* Compare Floating Point: FCMP facs,facd */
  { "fdd",   IFMT_AC2NC, 0x81E8, ISA_ECLIPSE, 0 },	/* Divide Double (FPAC by FPAC): FDD facs,facd */
  { "fdmd",  IFMT_ACEAXF, 0x83E8, ISA_ECLIPSE, 0 },	/* Divide Double (FPAC by Memory): FDMD fpac,[@]disp15[,index] */
  { "fdms",  IFMT_ACEAXF, 0x83A8, ISA_ECLIPSE, 0 },	/* Divide Single (FPAC by Memory): FDMS fpac,[@]disp15[,index] */
  { "fds",   IFMT_AC2NC, 0x81A8, ISA_ECLIPSE, 0 },	/* Divide Single (FPAC by FPAC): FDS facs,facd */
  { "fexp",  IFMT_AC, 0xA668, ISA_ECLIPSE, 0 },		/* Load Exponent: FEXP fpac */
  { "ffas",  IFMT_AC2NC, 0x85A8, ISA_ECLIPSE, 0 },	/* Fix To AC: FFAS ac,fpac */
  { "ffmd",  IFMT_ACEAXF, 0x85E8, ISA_ECLIPSE, 0 },	/* Fix To Mmeory: FFMD fpac,[@]disp15[,index] */
  { "fhlv",  IFMT_AC, 0xE668, ISA_ECLIPSE, 0 },		/* Halve: FHLV fpac */
  { "fint",  IFMT_AC, 0xC668, ISA_ECLIPSE, 0 },		/* Integerize: FINT fpac */
  { "flas",  IFMT_AC2NC, 0x8528, ISA_ECLIPSE, 0 },	/* Float From AC: FLAS ac,fpac */
  { "fldd",  IFMT_ACEAXF, 0x8468, ISA_ECLIPSE, 0 },	/* Load Floating Point Double: FLDD fpac,[@]disp15[.index] */
  { "flds",  IFMT_ACEAXF, 0x8428, ISA_ECLIPSE, 0 },	/* Float Floating Point Single: FLDS fpac,[@]disp15[,index] */
  { "flmd",  IFMT_ACEAXF, 0x8568, ISA_ECLIPSE, 0 },	/* Float From Memory: FLMD fpac,[@]disp15[,index] */
  { "flst",  IFMT_EAXFD, 0xA6E8, ISA_ECLIPSE, 0 },	/* Load Floating Point Status: FLST [@]disp15[,index] */
  { "fmd",   IFMT_AC2NC, 0x8168, ISA_ECLIPSE, 0 },	/* Multiple Double (FPAC by FPAC): FMD facs,facd */
  { "fmmd",  IFMT_ACEAXF, 0x8368, ISA_ECLIPSE, 0 },	/* Multiply Double (FPAC by Memory): FMMD fpac,[@]disp15[,index] */
  { "fmms",  IFMT_ACEAXF, 0x8328, ISA_ECLIPSE, 0 },	/* Multiple Single (FPAC by Memory): FMMS fpac,[@]disp15[,index] */
  { "fmov",  IFMT_AC2NC, 0x8768, ISA_ECLIPSE, 0 },	/* Move Floating Point: FMOV facs,facd */
  { "fms",   IFMT_AC2NC, 0x8128, ISA_ECLIPSE, 0 },	/* Multiply Single (FPAC by FPAC): FMS facs,facd */
  { "fneg",  IFMT_AC, 0xE628, ISA_ECLIPSE, 0 },		/* Negate: FNEG fpac */
  { "fnom",  IFMT_AC, 0x8628, ISA_ECLIPSE, 0 },		/* Normalize: FNOM fpac */
  { "fns",   IFMT_NONE, 0x86A8, ISA_ECLIPSE, 0 },	/* No Skip: FNS */
  { "fpop",  IFMT_NONE, 0xEEE8, ISA_ECLIPSE, 0 },	/* Pop Floating Point State: FPOP */
  { "fpsh",  IFMT_NONE, 0xE6E8, ISA_ECLIPSE, 0 },	/* Push Floating Point State: FPSH */
  { "frh",   IFMT_AC, 0xA628, ISA_ECLIPSE, 0 },		/* Read High Word: FRH fpac */
  { "fsa",   IFMT_NONE, 0x8EA8, ISA_ECLIPSE, 0 },	/* Skip Always: FSA */
  { "fscal", IFMT_AC, 0x8668, ISA_ECLIPSE, 0 },		/* Scale: FSCAL fpac */
  { "fsd",   IFMT_AC2NC, 0x80E8, ISA_ECLIPSE, 0 },	/* Subtract Duble (FPAC from FPAC): FSD facs,facd */
  { "fseq",  IFMT_NONE, 0x96A8, ISA_ECLIPSE, 0 },	/* Skip On Zero: FSEQ */
  { "fsge",  IFMT_NONE, 0xAEA8, ISA_ECLIPSE, 0 },	/* Skip On Greater That Or Equal To Zero: FSGE */
  { "fsgt",  IFMT_NONE, 0xBEA8, ISA_ECLIPSE, 0 },	/* Skip On Greater That Zero: FSGT */
  { "fsle",  IFMT_NONE, 0xB6A8, ISA_ECLIPSE, 0 },	/* Skip On Less Than Or Equal To Zero: FSLE */
  { "fslt",  IFMT_NONE, 0xA6A8, ISA_ECLIPSE, 0 },	/* Skip On Less Than Zero: FSLT */
  { "fsmd",  IFMT_ACEAXF, 0x82E8, ISA_ECLIPSE, 0 },	/* Subtract Double (Memory from FPAC): FSMD fpac,[@]disp15[,index] */
  { "fsms",  IFMT_ACEAXF, 0x82A8, ISA_ECLIPSE, 0 },	/* Subtract Single (Memory From FPAC): FSMS fpac,[@]disp15[,index] */
  { "fsnd",  IFMT_NONE, 0xCEA8, ISA_ECLIPSE, 0 },	/* Skip On No Zero Divide */
  { "fsne",  IFMT_NONE, 0x9EA8, ISA_ECLIPSE, 0 },	/* Skip On Non-Zero: FSNE */
  { "fsner", IFMT_NONE, 0xFEA8, ISA_ECLIPSE, 0 },	/* Skip On No Error: FSNER */
  { "fsnm",  IFMT_NONE, 0xC6A8, ISA_ECLIPSE, 0 },	/* Skip On No Mantissa Overflow: FSNM */
  { "fsno",  IFMT_NONE, 0xE6A8, ISA_ECLIPSE, 0 },	/* Skip On No Overflow: FSNO */
  { "fsnod", IFMT_NONE, 0xEEA8, ISA_ECLIPSE, 0 },	/* Skip On No Overflow and No Zero Divide: FSNOD */
  { "fsnu",  IFMT_NONE, 0xD6A8, ISA_ECLIPSE, 0 },	/* Skip On No Underflow: FSNU */
  { "fsnud", IFMT_NONE, 0xDEA8, ISA_ECLIPSE, 0 },	/* Skip On No Underflow And No Zero Divide: FSNUD */
  { "fsnuo", IFMT_NONE, 0xF6A8, ISA_ECLIPSE, 0 },	/* Skip On No Underflow And No Overflow: FSNUO */
  { "fss",   IFMT_AC2NC, 0x80A8, ISA_ECLIPSE, 0 },	/* Subtract Single (FPAC from FPAC): FSS facs,facd */
  { "fsst",  IFMT_EAXFD, 0x86E8, ISA_ECLIPSE, 0 },	/* Store Floating Point Status: FSST [@]disp15[,index] */
  { "fstd",  IFMT_ACEAXF, 0x84E8, ISA_ECLIPSE, 0 },	/* Store Floating Point Double: FSTD fpac,[@]disp15[,index] */
  { "fsts",  IFMT_ACEAXF, 0x84A8, ISA_ECLIPSE, 0 },	/* Store Flaoting Point Single: FSTS fpac,[@]disp15[,index] */
  { "ftd",   IFMT_NONE, 0xCEE8, ISA_ECLIPSE, 0 },	/* Trap Disable: FTD */
  { "fte",   IFMT_NONE, 0xC6E8, ISA_ECLIPSE, 0 },	/* Trap Enable: FTE */
  { "hlv",   IFMT_AC, 0xC6F8, ISA_ECLIPSE, 0 },		/* Halve: HLV ac */
  { "hxl",   IFMT_ACI4, 0x8308, ISA_ECLIPSE, 0 },	/* Hex Shift Left: HXL n4,ac */
  { "hxr",   IFMT_ACI4, 0x8348, ISA_ECLIPSE, 0 },	/* Hex Shift Right: HXR n4,ac */
  { "inc",   IFMT_AC2, 0x8300, ISA_ALL, 0 },		/* Increment: INC[c][sh][#] acs,acd[,skip] */
  { "ior",   IFMT_AC2NC, 0x8108, ISA_ECLIPSE, 0 },	/* Inclusive OR: IOR acs,acd */
  { "iori",  IFMT_ACIX, 0x87F8, ISA_ECLIPSE, 0 },	/* Inclusive OR Immediate: IORI imm16,ac */
  { "isz",   IFMT_EA, 0x1000, ISA_ALL, 0 },		/* Increment And Skip If Zero: ISZ [@]disp8[,index] */
  { "jmp",   IFMT_EA, 0x0000, ISA_ALL, 0 },		/* Jump: JMP [@]disp8[,index] */
  { "jsr",   IFMT_EA, 0x0800, ISA_ALL, 0 },		/* Jump To Subroutine: JSR [@]disp8[,index] */
  { "lda",   IFMT_ACEA, 0x2000, ISA_ALL, 0 },		/* Load Accumulator: LDA ac,[@]disp8[,index] */
  { "ldb",   IFMT_AC2NC, 0x85C8, ISA_ECLIPSE, 0 },	/* Load Byte: LDB acs,acd */
  { "ldb",   IFMT_AC2N4B, 0x6101, ISA_NOVA4, 0 },	/* Load Byte: LDB acs,acd (special encoding) */
  { "lef",   IFMT_ACEA, 0x6000, ISA_ECLIPSE, 1 },	/* Load Effective Address: LEF ac,[@]disp8[,index] (only in user mode, otherwise I/O insn) */
  { "lob",   IFMT_AC2NC, 0x8508, ISA_ECLIPSE, 0 },	/* Locate Lead Bit: LOB acs,acd */
  { "lrb",   IFMT_AC2NC, 0x8548, ISA_ECLIPSE, 0 },	/* Locate and Reset Lead Bit: LRB acs,acd */
  { "lsh",   IFMT_AC2NC, 0x8288, ISA_ECLIPSE, 0 },	/* Logical Shift: LSH acs,acd */
  { "mov",   IFMT_AC2, 0x8200, ISA_ALL, 0 },		/* Move: MOV[c][sh][#] acs,acd[,skip] */
  { "msp",   IFMT_AC, 0x86F8, ISA_ECLIPSE, 0 },		/* Modify Stack Pointer: MSP ac */
  { "mul",   IFMT_NONE, 0xC7C8, ISA_ECLIPSE, 0 },	/* Unsigned Multiply: MUL */
  { "mul",   IFMT_NONE, 0x76C1, ISA_NOVA, 0 },		/* Unsigned Multiply: MUL or DOCP 2,MDV (not in the initial NOVA) */
  { "muls",  IFMT_NONE, 0xCFC8, ISA_ECLIPSE, 0 },	/* Signed Multiply: MULS */
  { "muls",  IFMT_NONE, 0x7E81, ISA_NOVA4, 0 },		/* Signed Multiply: MULS or DOCC 3,MDV */
  { "neg",   IFMT_AC2, 0x8100, ISA_ALL, 0 },		/* Negate: NEG[c][sh][#] acs,acd[,skip] */
  { "pop",   IFMT_AC2NC, 0x8688, ISA_ECLIPSE, 0 },	/* Pop Multiple Accumulators: POP acs,acd */
  { "popa",  IFMT_AC, 0x6381, ISA_NOVA3, 0 },		/* Pop Accumulator: POPA ac */
  { "popb",  IFMT_NONE, 0x8FC8, ISA_ECLIPSE, 0 },	/* Pop Block: POPB */
  { "popj",  IFMT_NONE, 0x9FC8, ISA_ECLIPSE, 0 },	/* Pop PC and Jump: POPJ */
  { "psh",   IFMT_AC2NC, 0x8648, ISA_ECLIPSE, 0 },	/* Push Multiple Accumulators: PSH acs,acd */
  { "psha",  IFMT_AC, 0x6301, ISA_NOVA3, 0 },		/* Push Accumulator: PSHA ac */
  { "pshj",  IFMT_EAX, 0x84B8, ISA_ECLIPSE, 0 },	/* Push Jump: PSHJ [@]disp15[,index] */
  { "pshr",  IFMT_NONE, 0x87C8, ISA_ECLIPSE, 0 },	/* Push Return Address: PSHR */
  { "ret",   IFMT_NONE, 0x6581, ISA_NOVA3, 0 },		/* Return: RET */
  { "rstr",  IFMT_NONE, 0xEFC8, ISA_ECLIPSE, 0 },	/* Restore: RSTR */
  { "rtn",   IFMT_NONE, 0xAFC8, ISA_ECLIPSE, 0 },	/* Return: RTN */
  { "sav",   IFMT_NONE, 0x6501, ISA_NOVA3, 0 },		/* Save: SAV */
  { "save",  IFMT_I16X, 0xE7C8, ISA_ECLIPSE, 0 },	/* Save: SAVE imm16 */
  { "sbi",   IFMT_ACI4, 0x8048, ISA_ECLIPSE, 0 },	/* Subtract Immediate: SBI n4,ac */
  { "scl",   IFMT_NONE, 0xAF48, ISA_ECLIPSE, 1 },	/* SCL is an alias for SYC 1,1 */
  { "sge",   IFMT_AC2NC, 0x8248, ISA_ECLIPSE, 0 },	/* Skip If ACS Greater Than Or Equal to ACD: SGE acs,acd */
  { "sgt",   IFMT_AC2NC, 0x8208, ISA_ECLIPSE, 0 },	/* Skip If ACS Greater Than ACD: SGT acs,acd */
  { "snb",   IFMT_AC2NC, 0x85F8, ISA_ECLIPSE, 0 },	/* Skip On Non-Zero Bit: SNB acs,acd */
  { "sta",   IFMT_ACEA, 0x4000, ISA_ALL, 0 },		/* Store Accumulator: STA ac,[@]disp8[,index] */
  { "stb",   IFMT_AC2NC, 0x8608, ISA_ECLIPSE, 0 },	/* Store Byte: STB acs,acd */
  { "stb",   IFMT_AC2N4B, 0x6401, ISA_NOVA4, 0 },	/* Store Byte: LDB acs,acd (special encoding) */
  { "sub",   IFMT_AC2, 0x8500, ISA_ALL, 0 },		/* Subtract: SUB[c][sh][#] acs,acd[,skip] */
  { "svc",   IFMT_NONE, 0x8748, ISA_ECLIPSE, 1 },	/* SVC is an alias for SYC 0,0 */
  { "syc",   IFMT_AC2NC, 0x8748, ISA_ECLIPSE, 0 },	/* System Call: SYC acs,acd */
  { "szb",   IFMT_AC2NC, 0x8488, ISA_ECLIPSE, 0 },	/* Skip On Zero Bit: SZB acs,acd */
  { "szbo",  IFMT_AC2NC, 0x84C8, ISA_ECLIPSE, 0 },	/* Skip On Zero Bit And Set To One: SZBO acs,acd (typo in S/140 manual!) */
  { "xch",   IFMT_AC2NC, 0x81C8, ISA_ECLIPSE, 0 },	/* Exchange Accumulators: XCH acs,acd */
  { "xct",   IFMT_AC, 0xA6F8, ISA_ECLIPSE, 0 },		/* Execute: XCT ac */
  { "xop",   IFMT_AC2XOP, 0x8018, ISA_ECLIPSE, 0 },	/* Extended Operation: XOP acs,acd,imm5 (special encoding) */
  { "xop1",  IFMT_AC2XOP1, 0x8038, ISA_ECLIPSE, 0 },	/* Alternate Extended Operation: XOP1 acs,acd,imm4 (special encoding) */
  { "xor",   IFMT_AC2NC, 0x8148, ISA_ECLIPSE, 0 },	/* Exclusive OR: XOR acs,acd */
  { "xori",  IFMT_ACIX, 0xA7F8, ISA_ECLIPSE, 0 },	/* Exclusive OR Immediate: XORI imm16,ac */

  /* General I/O Instructions */
  { "dia",   IFMT_IOFAD, 0x6100, ISA_ALL, 0 },		/* Data In A: DIA[f] ac,device */
  { "dib",   IFMT_IOFAD, 0x6300, ISA_ALL, 0 },		/* Data In B: DIB[f] ac,device */
  { "dic",   IFMT_IOFAD, 0x6500, ISA_ALL, 0 },		/* Data In C: DIC[f] ac,device */
  { "doa",   IFMT_IOFAD, 0x6200, ISA_ALL, 0 },		/* Data Out A: DOA[f] ac,device */
  { "dob",   IFMT_IOFAD, 0x6400, ISA_ALL, 0 },		/* Data Out B: DOB[f] ac,device */
  { "doc",   IFMT_IOFAD, 0x6600, ISA_ALL, 0 },		/* Data Out C: DOC[f] ac,device */
  { "nio",   IFMT_IOFD, 0x6000, ISA_ALL, 0 },		/* No I/O Transfer: NIO[f] device (no ac, typo in S/140 manual)  */
  { "skp",   IFMT_IOTD, 0x6700, ISA_ALL, 0 },		/* IO Skip: SKP[t] device */

  /* Central Processor */
  { "halt",  IFMT_NONE, 0x663F, ISA_ALL, 0 },		/* Halt: HALT or DOC 0,CPU */
  { "inta",  IFMT_AC, 0x633F, ISA_ALL, 0 },		/* Interrupt Acknowledge: INTA ac or DIB ac,CPU */
  { "intds", IFMT_NONE, 0x60BF, ISA_ALL, 0 },		/* Interrupt Disable: INTDS or NIOC CPU */
  { "inten", IFMT_NONE, 0x607F, ISA_ALL, 0 },		/* Interrupt Enable: INTEN or NIOS CPU */
  { "iorst", IFMT_NONE, 0x653F, ISA_ALLXuNOVA, 0 },	/* I/O Reset: IORST or DIC 0,CPU */
  { "iorst", IFMT_NONE, 0x623F, ISA_uNOVA, 0 },		/* I/O Reset: IORST or DOAC 0,CPU */
  { "msko",  IFMT_AC, 0x643F, ISA_ALL, 0 },		/* Mask Out: MSKO ac or DOB ac,CPU */
  { "nclid", IFMT_NONE, 0x683F, ISA_ECLIPSE, 0 },	/* Central Processor Identification (S/280, maybe not S/140) */
  { "reads", IFMT_AC, 0x613F, ISA_ALLXuNOVA, 0 },	/* Read Switches: READS ac or DIA ac,CPU */
  { "reads", IFMT_AC, 0x6104, ISA_uNOVA, 0 },		/* Read Switches: READS as or DIA ac,HHC */

  /* Real Time Clock */
  { "rtcen", IFMT_NONE, 0x723F, ISA_uNOVA, 0 },		/* Real-time Clock Enable: RTCEN or DOA 2,CPU */
  { "rtcds", IFMT_NONE, 0x6A3F, ISA_uNOVA, 0 },		/* Real-time Clock Disable: RTCDS or DOA 1,CPU */

  /* Vectored I/O Instruction */
  { "vct",    IFMT_EAXNX, 0x63FF, ISA_ECLIPSE, 0 },	/* Vector On Interrupting Device Code: VCT [@]disp15 (no index, typo in Eclipse manuals) */

  /* Memory Management and Protection Unit */
  { "lmp",    IFMT_NONE, 0x9708, ISA_ECLIPSE, 0 },	/* Load Map: LMP */

  /* STACK MANIPULATION INSTRUCTIONS */
  { "mtsp",  IFMT_AC, 0x6201, ISA_NOVA3, 0 },		/* Move To Stack Pointer: MTSP ac */
  { "mtfp",  IFMT_AC, 0x6001, ISA_NOVA3, 0 },		/* Move To Frame Pointer: MTFP ac */
  { "mfsp",  IFMT_AC, 0x6281, ISA_NOVA3, 0 },		/* Move From Stack Pointer: MFSP ac */
  { "mffp",  IFMT_AC, 0x6081, ISA_NOVA3, 0 },		/* Move From Frame Pointer: MFFP ac */

  /* PROGRAM FLOW ALTERATION */
  { "trap",  IFMT_AC2T, 0x8008, ISA_NOVA3, 0 },		/* Trap: TRAP acs,acd,imm7 (special encoding) */

  /* FLOATING POINT ARITHMETIC */
  { ".flds", IFMT_AC, 0x64FC, ISA_NOVA, 0 },		/* Load Single: .FLDS ac or DOBP ac,FPU1 */
  { ".fldd", IFMT_AC, 0x64FD, ISA_NOVA, 0 },		/* Load Double: .FLDD ac or DOBP ac,FPU2 */
  { ".fsrs", IFMT_AC, 0x647C, ISA_NOVA, 0 },		/* Store Single: .FSRS ac or DOBS ac,FPU1 */
  { ".fsrd", IFMT_AC, 0x647D, ISA_NOVA, 0 },		/* Store Double: .FSRD ac or DOBS ac,FPU2 */
  { ".fas",  IFMT_AC, 0x623C, ISA_NOVA, 0 },		/* Add Single: .FAS ac or DOA ac,FPU1 */
  { ".fad",  IFMT_AC, 0x623D, ISA_NOVA, 0 },		/* Add Double: .FAD ac or DOA ac,FPU2 */
  { ".fss",  IFMT_AC, 0x627C, ISA_NOVA, 0 },		/* Subtract Single: .FSS ac or DOAS ac,FPU1 */
  { ".fsd",  IFMT_AC, 0x627D, ISA_NOVA, 0 },		/* Subtract Double: .FSD ac or DOAS ac,FPU2 */
  { ".fms",  IFMT_AC, 0x62FC, ISA_NOVA, 0 },		/* Multiply Single: .FMS ac or DOAP ac,FPU1 */
  { ".fmd",  IFMT_AC, 0x62FD, ISA_NOVA, 0 },		/* Multiply Double: .FMD ac or DOAP ac,FPU2 */
  { ".fds",  IFMT_AC, 0x62BC, ISA_NOVA, 0 },		/* Divide Single: .FDS ac or DOAC ac,FPU1 (typo in Nova manuals) */
  { ".fdd",  IFMT_AC, 0x62BD, ISA_NOVA, 0 },		/* Divide Double: .FDD ac or DOAC ac,FPU2 */
  { ".fmft", IFMT_NONE, 0x60FD, ISA_NOVA, 0 },		/* Move FPAC To TEMP: .FMFT or NIOP FPU2 */
  { ".fmtf", IFMT_NONE, 0x60BD, ISA_NOVA, 0 },		/* Move TEMP To FPAC: .FMTF or NIOC FPU2 */
  { ".fats", IFMT_NONE, 0x663C, ISA_NOVA, 0 },		/* Add TEMP To FPAC (Single): .FATS or DOC 0,FPU1 */
  { ".fatd", IFMT_NONE, 0x663D, ISA_NOVA, 0 },		/* Add TEMP To FPAC (Double): .FATD or DOC 0,FPU2 */
  { ".fsts", IFMT_NONE, 0x667C, ISA_NOVA, 0 },		/* Subtract TEMP From FPAC (Single): .FSTS or DOCS 0,FPU1 */
  { ".fstd", IFMT_NONE, 0x667D, ISA_NOVA, 0 },		/* Subtract TEMP From FPAC (Double): .FSTD or DOCS 0,FPU2 */
  { ".fmts", IFMT_NONE, 0x66FC, ISA_NOVA, 0 },		/* Multiply FPAC By TEMP (Single): .FMTS or DOCP 0,FPU1 */
  { ".fmtd", IFMT_NONE, 0x66FD, ISA_NOVA, 0 },		/* Multiply FPAC By TEMP (Double): .FMTD or DOCP 0,FPU2 */
  { ".fdts", IFMT_NONE, 0x66BC, ISA_NOVA, 0 },		/* Divide FPAC By TEMP (Single): .FDTS or DOCC 0,FPU1 */
  { ".fdtd", IFMT_NONE, 0x66BD, ISA_NOVA, 0 },		/* Divide FPAC By TEMP (Double): .FDTD or DOCC 0,FPU2 */
  { ".fabs", IFMT_NONE, 0x60FC, ISA_NOVA, 0 },		/* Absolute Value: .FABS or NIOP FPU1 */
  { ".fclr", IFMT_NONE, 0x607C, ISA_NOVA, 0 },		/* Clear FPAC: .FCLR or NIOS FPU1 */
  { ".fldx", IFMT_AC, 0x64BD, ISA_NOVA, 0 },		/* Load Exponent: .FLDX ac or DOBC ac,FPU2 */
  { ".fneg", IFMT_NONE, 0x60BC, ISA_NOVA, 0 },		/* Negate: .FNEG or NIOC FPU1 */
  { ".fnrm", IFMT_NONE, 0x607D, ISA_NOVA, 0 },		/* Normalize: .FNRM or NIOS FPU2 */
  { ".fhwd", IFMT_AC, 0x613C, ISA_NOVA, 0 },		/* Read High Word: .FHWD ac or DIA ac,FPU1 */
  { ".fscl", IFMT_AC, 0x643D, ISA_NOVA, 0 },		/* Scale: .FCSL ac or DOB ac,FPU2 */
  { ".frst", IFMT_AC, 0x61BE, ISA_NOVA, 0 },		/* Read Status: .FRST ac or DIAC ac,FPU */
  { ".fwst", IFMT_AC, 0x623E, ISA_NOVA, 0 },		/* Write Status: .FWST av or DOA ac,FPU */

  /* The binutils/testsuite/binutils-all/dw2-decodedline.S test case erroneously assumes
     the target has a "nop" instruction.  It should have used the .nop directive instead.  */
  { "nop",   IFMT_NONE, 0x8200, ISA_ALL, 1 },		/* NOP is an alias for "MOV 0,0" */
};

const unsigned int eclipse_nr_insns = sizeof (eclipse_insns) / sizeof (eclipse_insns[0]);

/* Notes:
 * - The table in the S/140 manual has obvious formatting errors where some
 *   device names are placed on the wrong lines / device codes.
 */
const struct eclipse_device eclipse_devices[] =
{
  /* 000: unassigned */
  { 001, "WCS", ISA_ECLIPSE },			/* Writeable control store option (S/140, maybe not S/280) */
  { 001, "ABL", ISA_ECLIPSE | DEV_ALIAS },	/* Automatic Boot Load (ABL) register */
  { 001, "MDV", ISA_NOVA },			/* Multiply/Divide */
  { 002, "ERCC", ISA_ECLIPSE },			/* Error checking and correction */
  { 002, "MMU", ISA_NOVA3 },			/* Memory Management Unit */
  { 002, "MMPU", ISA_NOVA | DEV_ALIAS },	/* Memory Management and Protection Unit */
  { 002, "MAP", ISA_NOVA3 | DEV_ALIAS },	/* Memory Management and Protection Unit */
  { 003, "MMU1", ISA_NOVA3 },			/* Memory Management Unit */
  { 003, "MAP1", ISA_NOVA3 | DEV_ALIAS },	/* Memory Management and Protection Unit */
  { 003, "MAP", ISA_ECLIPSE },			/* Memory allocation and protection */
  { 004, "PAR", ISA_NOVA3 },			/* Memory Parity */
  { 004, "UPSC", ISA_ECLIPSE },			/* Universal Power Supply Controller (S/280, maybe not S/140) */
  { 004, "HHC", ISA_uNOVA },			/* Hand-Held Console */
  { 005, "BMC", ISA_ECLIPSE },			/* Burst multiplexor channel */
  { 006, "MCAT", ISA_ALL },			/* Multiprocessor adapter transmitter */
  { 007, "MCAR", ISA_ALL },			/* Multiprocessor adapter receiver */
  { 010, "TTI", ISA_ALL },			/* TTY input */
  { 011, "TTO", ISA_ALL },			/* TTY output */
  { 012, "PTR", ISA_ALL },			/* Paper tape reader */
  { 013, "PTP", ISA_ALL },			/* Paper tape punch */
  { 014, "RTC", ISA_ALL },			/* Real-time clock */
  { 015, "PLT", ISA_ALL },			/* Incremental plotter */
  { 016, "CDR", ISA_ALL },			/* Card reader */
  { 017, "LPT", ISA_ALL },			/* Line printer */
  { 020, "DSK", ISA_ALL },			/* Fixed head disc */
  { 021, "ADCV", ISA_ALL },			/* A/D converter */
  { 022, "MTA", ISA_ALL },			/* Magnetic tape */
  { 023, "DACV", ISA_ALL },			/* D/A converter */
  { 024, "DCM", ISA_ALL },			/* Data communications multiplexor */
  /* 025: unassigned */
  { 026, "DKB", ISA_ECLIPSE },			/* Fixed-head DG/Disk */
  { 027, "DPF", ISA_ECLIPSE },			/* DG/Disk storage subsystem */
  { 030, "QTY", ISA_ALL },			/* Asynchronous hardware multiplexor */
  { 030, "SLA", ISA_ALL | DEV_ALIAS },		/* Synchronous line adapter */
  { 031, "IBM1", ISA_ALL },			/* IBM 360/370 interface */
  { 032, "IBM2", ISA_ALL },			/* IBM 360/370 interface */
  { 033, "DKP", ISA_ALL },			/* Moving head disk */
  { 034, "CAS", ISA_ALL },			/* Cassette tape */
  { 034, "DCU", ISA_ECLIPSE | DEV_ALIAS },	/* Data control unit */
  { 034, "MX1", ISA_ECLIPSE | DEV_ALIAS },	/* Multiline asynchronous controller */
  { 034, "MUX", ISA_NOVA | DEV_ALIAS },		/* Multiline asynchronous controller */
  { 035, "MX2", ISA_ECLIPSE },			/* Multiline asynchronous controller */
  { 035, "CRC", ISA_NOVA },			/* Multiline asynchronous controller */
  { 036, "IPB", ISA_ALL },			/* Interprocessor bus--half duplex */
  { 037, "IVT", ISA_ALL },			/* IPB watchdog timer */
  { 040, "DPI", ISA_ALL },			/* IPB full duplex input */
  { 040, "SCR", ISA_ALL | DEV_ALIAS },		/* Synchronous communication receiver */
  { 041, "DPO", ISA_ALL },			/* IPB full duplex output */
  { 041, "SCT", ISA_ALL | DEV_ALIAS },		/* Synchronous communication transmitter */
  { 042, "DIO", ISA_ALL },			/* Digital I/O */
  { 043, "DIOT", ISA_ALL },			/* Digital I/O timer */
  { 043, "PIT", ISA_ECLIPSE | DEV_ALIAS },	/* Programmable interval timer */
  { 044, "MXM", ISA_ALL },			/* Modem control for MX1/MX2 */
  /* 045: unassigned */
  { 046, "MCAT1", ISA_ALL },			/* Second multiprocessor transmitter */
  { 047, "MCAR1", ISA_ALL },			/* Second multiprocessor receiver */
  { 050, "TTI1", ISA_ALL },			/* Second TTY input */
  { 051, "TTO1", ISA_ALL },			/* Second TTY output */
  { 052, "PTR1", ISA_ALL },			/* Second paper tape reader */
  { 053, "PTP1", ISA_ALL },			/* Second paper tape punch */
  { 054, "RTC1", ISA_ALL },			/* Second real-time clock */
  { 055, "PLT1", ISA_ALL },			/* Second incremental plotter */
  { 056, "CDR1", ISA_ALL },			/* Second card reader */
  { 057, "LPT1", ISA_ALL },			/* Second line printer */
  { 060, "DSK1", ISA_ALL },			/* Second fixed head disc */
  { 061, "ADCV1", ISA_ALL },			/* Second A/D converter */
  { 062, "MTA1", ISA_ALL },			/* Second magnetic tape */
  { 063, "DACV1", ISA_ALL },			/* Second D/A converter */
  /* 064: Alternate location for FPU1, NOVA, no mnemonic */
  { 065, "IOP1", ISA_ECLIPSE },			/* Host to IOP interface */
  /* 065: Alternate location for FPU2, NOVA, no mnemonic */
  { 066, "DKB1", ISA_ECLIPSE },			/* Second fixed-head DG/Disk */
  /* 066: Alternate location for FPU, NOVA, no mnemonic */
  { 067, "DPF1", ISA_ECLIPSE },			/* Second DG/Disk storage subsystem */
  { 070, "QTY1", ISA_ALL },			/* Second asynchronous hardware multiplexor */
  { 070, "SLA1", ISA_ALL | DEV_ALIAS },		/* Second synchronous line adapter */
  /* 071: Second IBM 360/370 interface, ALL, no mnemonic */
  /* 072: Second IBM 360/370 interface, ALL, no mnemonic */
  { 073, "DKP1", ISA_ALL },			/* Second moving head disc */
  { 074, "CAS1", ISA_ALL },			/* CAS1: Second cassette tape */
  { 074, "FPU1", ISA_NOVA | DEV_ALIAS },	/* Floating point, or Second multiline asynchronous controller */
  /* 074: Second multiline asynchronous controller, ALL, no mnemonic */
  { 075, "FPU2", ISA_NOVA },			/* Floating point, or Second multiline asynchronous controller */
  /* 075: Second multiline asynchronous controller, ALL, no mnemonic */
  { 076, "DPU", ISA_ECLIPSE },			/* DCU to host interface */
  { 076, "FPU", ISA_NOVA },			/* Floating point */
  { 077, "CPU", ISA_ALL },			/* Central processor and console functions */
};

const unsigned int eclipse_nr_devices = sizeof (eclipse_devices) / sizeof (eclipse_devices[0]);

/* Check if ISA is a member of SELECTED.  */
bool
eclipse_isa_member (unsigned char isa, unsigned char selected)
{
  if (isa == ISA_ALL)
    return true;

  switch (selected)
    {
    case ISA_ECLIPSE:
      return isa == ISA_ALLXuNOVA || isa == ISA_ECLIPSE;
    case ISA_NOVA:
      return isa == ISA_ALLXuNOVA || isa == ISA_NOVA;
    case ISA_NOVA3:
      return isa == ISA_ALLXuNOVA || isa == ISA_NOVA || isa == ISA_NOVA3;
    case ISA_NOVA4:
      return isa == ISA_ALLXuNOVA || isa == ISA_NOVA || isa == ISA_NOVA3 || isa == ISA_NOVA4;
    case ISA_uNOVA:
      return isa == ISA_NOVA || isa == ISA_NOVA3 || isa == ISA_uNOVA;
    default:
      return false;
    }
}

/* Map from IFMT_* to an array of operand descriptors.  */
const unsigned char
eclipse_opnd_descs[][4] =
{
  [IFMT_NONE] = { OPND_END, },
  [IFMT_EA] = { OPND_DISP8, OPND_INDEX, OPND_END, },
  [IFMT_EAX] = { OPND_DISP15, OPND_INDEX, OPND_END, },
  [IFMT_EAXFD] = { OPND_DISP15, OPND_INDEX | MOD_ACD, OPND_END, },
  [IFMT_EAXNX] = { OPND_DISP15, OPND_END, },
  [IFMT_AC] = { OPND_AC | MOD_ACD, OPND_END, },
  [IFMT_ACEA] = { OPND_AC | MOD_ACD, OPND_DISP8, OPND_INDEX, OPND_END, },
  [IFMT_ACEAX] = { OPND_AC | MOD_ACD, OPND_DISP15, OPND_INDEX, OPND_END, },
  [IFMT_ACEAXNI] = { OPND_AC | MOD_ACD, OPND_DISP16, OPND_INDEX, OPND_END, },
  [IFMT_ACEAXF] = { OPND_AC | MOD_ACD, OPND_DISP15, OPND_INDEX | MOD_ACS, OPND_END, },
  [IFMT_ACIX] = { OPND_AC | MOD_ACD, OPND_IMM16, OPND_END, },
  [IFMT_ACI4] = { OPND_N4, OPND_AC | MOD_ACD, OPND_END, },
  [IFMT_AC2] = { OPND_AC | MOD_ACS, OPND_AC | MOD_ACD, OPND_SKIP, OPND_END, },
  [IFMT_AC2NC] = { OPND_AC | MOD_ACS, OPND_AC | MOD_ACD, OPND_END, },
  [IFMT_AC2CLM] = { OPND_AC | MOD_ACS, OPND_AC | MOD_ACD, OPND_END, },
  [IFMT_AC2N4B] = { OPND_AC | MOD_N4B, OPND_AC | MOD_ACD, OPND_END, },
  [IFMT_AC2T] = { OPND_AC | MOD_ACS, OPND_AC | MOD_ACD, OPND_IMM7, OPND_END, },
  [IFMT_AC2XOP] = { OPND_AC | MOD_ACS, OPND_AC | MOD_ACD, OPND_IMM5, OPND_END, },
  [IFMT_AC2XOP1] = { OPND_AC | MOD_ACS, OPND_AC | MOD_ACD, OPND_IMM4, OPND_END, },
  [IFMT_I16X] = { OPND_IMM16, OPND_END, },
  [IFMT_IOFAD] = { OPND_AC | MOD_ACD, OPND_DEV, OPND_END, },
  [IFMT_IOFD] = { OPND_DEV, OPND_END, },
  [IFMT_IOTD] = { OPND_DEV, OPND_END, },
};
