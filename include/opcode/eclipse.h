/* Opcodes support for the DG Eclipse/Nova processors.
   Copyright (C) 2026 Free Software Foundation, Inc.
   Contributed by Mikael Pettersson <mikpelinux@gmail.com>.

   This file is part of GNU Binutils.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the license, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; see the file COPYING3.  If not,
   see <http://www.gnu.org/licenses/>.  */

#ifndef _OPCODE_ECLIPSE_H_
#define _OPCODE_ECLIPSE_H_

/* Instruction formats.
 *
 * Words are 16 bits wide. The MSB is bit 0 and the LSB is bit 15.
 *
 * NO ACCUMULATOR-EFFECTIVE ADDRESS
 *
 * |-----------------------------------------|
 * | 000 | opcode | @ | index | displacement |
 * |-----------------------------------------|
 * | 012 |  3  4  | 5 | 6   7 | 8         15 |
 *
 * Bits 0-2 are 000 and bits 3-4 contain the operation code.
 * Bits 5-15 specify the effective address.
 *
 * ONE ACCUMULATOR-EFFECTIVE ADDRESS
 *
 * | 0 | opcode | ac  | @ | index | displacement |
 * |---------------------------------------------|
 * | 0 |  1  2  | 3 4 | 5 | 6   7 | 8         15 |
 *
 * Bit 0 is 0 and bits 1-2 contain the operation code.
 * Bits 3-4 specify the accumulator for the operation.
 * Bits 5-15 specify the effective address.
 *
 * TWO ACCUMULATOR-MULTIPLE OPERATION
 *
 * | 1 | ACS | ACD | OPCODE | SH  |   C   | #  | SKIP  |
 * |---------------------------------------------------|
 * | 0 | 1 2 | 3 4 | 5    7 | 8 9 | 10 11 | 12 | 13 15 |
 *
 * Bit 0 is 1 and bits 5-7 contain the operation code.
 * Bits 1-2 specify the source accumulator, and bits 3-4 specify
 * the destination accumulator.
 * Bits 8-9 specify the actions of the shifter, bits 10-11 specify
 * how the carry is initialized, bit 12 specifies if the result is
 * written to the destination accumulator, and bits 13-15 specify
 * the skip test.
 *
 * NOTE: Many instruction encodings with both no-load and no-skip
 * have been claimed by new instructions in Nova 4 and Eclipse.
 *
 * INPUT/OUTPUT
 *
 * | 0 1 1 | AC  | OPCODE | CONTROL | DEVICE CODE |
 * |----------------------------------------------|
 * | 0 1 2 | 3 4 | 5    7 | 8     9 | 10       15 |
 *
 * Bits 0-2 are 011 and bits 5-7 contain the operation code.
 * Bits 3-4 specify the accumulator, bits 8-9 specify the control signal,
 * and bits 10-15 contain the device code.
 */

/* instruction formats */
enum eclipse_insn_fmt
{
  IFMT_NONE = 0,	/* No operands, one word */
  IFMT_EA,		/* Effective address ([@]disp8[,index]), no AC, one word */
  IFMT_EAX,		/* Effective address ([@]disp15[,index]), no AC, disp in 2nd word (Eclipse) */
  IFMT_EAXFD,		/* Effective address ([@]disp15[,index]), no AC, disp in 2nd word, index in acd (Eclipse) */
  IFMT_EAXNX,		/* Effective address ([@]disp15), no AC or index, disp in 2nd word (Eclipse) */
  IFMT_AC,		/* AC but no effective address (acd), one word */
  IFMT_ACEA,		/* AC and effective address (acd,[@]disp8[,index]), one word */
  IFMT_ACEAX,		/* AC and effective address (acd,[@]disp15[,index]), disp in 2nd word (Eclipse) */
  IFMT_ACEAXNI,		/* AC and effective address (acd,disp16[,index]), no indirect, disp in 2nd word (Eclipse) */
  IFMT_ACEAXF,		/* AC and effective address (acd,[@]disp15[,index]), disp in 2nd word, index in acs (Eclipse) */
  IFMT_ACIX,		/* AC and imm16 (imm16,acd), imm16 in 2nd word (Eclipse) */
  IFMT_ACI4,		/* AC and imm4 (imm4,acd), imm4 is [1-4] encoded as [0-3] in acs, one word (Eclipse) */
  IFMT_AC2,		/* Source and destination ACs with controls (<insn>[c][sh][#] acs,acd[,skip]), one word */
  IFMT_AC2NC,		/* Source and destination ACs (acs,acd), no controls, one word (Eclipse) */
  IFMT_AC2CLM,		/* AC2NC, CLM instruction (acs,acd), if acs=acd two additional words follow (Eclipse) */
  IFMT_AC2N4B,		/* AC2NC, Nova 4 Byte Instructions (acs,acd), acs is in bits 8-9 (Nova 4) */
  IFMT_AC2T,		/* Source and destination ACs and imm7 (acs,acd,imm7), one word (Nova 3/4) */
  IFMT_AC2XOP,		/* Source and destination ACs and imm5 (acs,acd,imm5), one word (Eclipse) */
  IFMT_AC2XOP1,		/* Source and destination ACs and imm4 (acs,acd,imm4), one word (Eclipse) */
  IFMT_I16X,		/* imm16 (imm16), no AC or EA, imm16 in 2nd word (Eclipse) */
  IFMT_IOFAD,		/* I/O with F-flag, ac, and device (<insn>[f] acd,device), one word */
  IFMT_IOFD,		/* I/O with F-flag and device (<insn>[f] device), no ac, one word */
  IFMT_IOTD,		/* I/O with T-flag and device (<insn>[t] device), no ac, one word */
};

/* ISA level */
enum eclipse_isa_level
{
  ISA_ALL = 0,		/* All Novas and Eclipses */
  ISA_ECLIPSE,		/* All Eclipses, not Nova */
  ISA_NOVA,		/* All Novas, not Eclipse */
  ISA_NOVA3,		/* Nova 3, microNOVA, and Nova 4 */
  ISA_NOVA4,		/* Nova 4 */
  ISA_uNOVA,		/* microNOVA */
  ISA_ALLXuNOVA,	/* ISA_ALL except ISA_uNOVA */
};

struct eclipse_insn
{
  char name[5+1];		/* longest non-suffixed name is 5 characters */
  unsigned char ifmt;		/* one of IFMT_* */
  unsigned short opcode;
  unsigned char isa_level;	/* one of ISA_* */
  unsigned char priority;	/* how to resolve aliasing conflicts */
};

extern const struct eclipse_insn eclipse_insns[];
extern const unsigned int eclipse_nr_insns;

#define DEV_ALIAS	128	/* secondary alias for another name */

struct eclipse_device
{
  unsigned char code;		/* [0,077] */
  char name[6];
  unsigned char isa_level;	/* (one of ISA_*) | (DEV_ALIAS or 0) */
};

extern const struct eclipse_device eclipse_devices[];
extern const unsigned int eclipse_nr_devices;

extern bool eclipse_isa_member (unsigned char isa, unsigned char selected);

/* Operand descriptors used to guide both assembly and disassembly of
   operands in instruction words.  Each descriptor is 8 bits, with the
   low 4 bits specifying the type of the operand, and the high 2 bits
   containing a type-specific modifier.  */
enum
{
  OPND_END = 0,
  OPND_AC,	/* mod: MOD_ACS, MOD_ACD, MOD_N4B */
  OPND_INDEX,	/* mod: MOD_ACS, MOD_ACD, optional, never first, always last */
  OPND_SKIP,	/* optional, never first, always last */
  OPND_DISP16,	/* relocatable */
  OPND_DISP15,	/* relocatable */
  OPND_DISP8,	/* relocatable */
  OPND_IMM16,
  OPND_IMM7,
  OPND_IMM5,
  OPND_IMM4,
  OPND_N4,
  OPND_DEV,

  MOD_ACS = 64,		/* AC or INDEX: place in ACS field */
  MOD_ACD = 128,	/* AC or INDEX: place in ACD field */
  MOD_N4B = 192,	/* AC: place in bits 8-9 (DG bit order) field */
};

/* Map from IFMT_* to an array of operand descriptors.  */
extern const unsigned char eclipse_opnd_descs[][4];

#endif /* _OPCODE_ECLIPSE_H_ */
