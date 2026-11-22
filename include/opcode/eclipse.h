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
#define IFMT_NONE	0	/* No operands, one word */
#define IFMT_EA		1	/* Effective address ([@]disp[,index]), no AC, one word */
#define IFMT_EAX	2	/* Effective address ([@]disp[,index]), no AC, disp in 2nd word (Eclipse) */
#define IFMT_EAXF	3	/* Effective address ([@]disp[,index]), no AC, disp in 2nd word, index in acs (Eclipse) */
#define IFMT_EAXNX	4	/* Effective address ([@]disp), no AC or index, disp in 2nd word (Eclipse) */
#define IFMT_AC		5	/* AC but no effective address, one word */
#define IFMT_ACEA	6	/* AC and effective address (ac,[@]disp[,index]), one word */
#define IFMT_ACEAX	7	/* AC and effective address (ac,[@]disp[,index]), disp in 2nd word (Eclipse) */
#define IFMT_ACEAXNI	8	/* AC and effective address (ac,disp[,index]), no indirect, disp in 2nd word (Eclipse) */
#define IFMT_ACEAXF	9	/* AC and effective address (ac,[@]disp[,index]), disp in 2nd word, index in acs (Eclipse) */
#define IFMT_ACIX	10	/* AC and imm16 (imm16,ac), imm16 in 2nd word (Eclipse) */
#define IFMT_ACI4	11	/* AC and imm4 (imm4,ac), imm4 is [1-4] encoded as [0-3], one word (Eclipse) */
#define IFMT_AC2	12	/* Source and destination ACs with controls (<insn>[c][sh][#] acs,acd[,skip]), one word */
#define IFMT_AC2NC	13	/* Source and destination ACs (acs,acd), no controls, one word (Eclipse) */
#define IFMT_AC2CLM	14	/* AC2NC, CLM instruction: if acs=acd two additional words follow (Eclipse) */
#define IFMT_AC2N4B	15	/* AC2NC, Nova 4 Byte Instructions: acs is in index field (Nova 4) */
#define IFMT_AC2T	16	/* Source and desctination ACs and imm7, one word (Nova 3/4) */
#define IFMT_AC2XOP	17	/* Source and desctination ACs and imm5, one word (Eclipse) */
#define IFMT_AC2XOP1	18	/* Source and desctination ACs and imm4, one word (Eclipse) */
#define IFMT_I16X	19	/* imm16 (imm16), no AC or EA, imm16 in 2nd word (Eclipse) */
#define IFMT_IOFAD	20	/* I/O with F-flag, ac, and device (<insn>[f] ac,device), one word */
#define IFMT_IOFD	21	/* I/O with F-flag and device (<insn>[f] device), no ac, one word */
#define IFMT_IOTD	22	/* I/O with T-flag and device (<insn>[t] device), no ac, one word */

/* ISA level */
#define ISA_ALL		0	/* All Novas and Eclipses */
#define ISA_ALLXuNOVA	1	/* ISA_ALL except ISA_uNOVA */
#define ISA_ECLIPSE	2	/* All Eclipses, not Nova */
#define ISA_NOVA	3	/* All Novas, not Eclipse */
#define ISA_NOVA3	4	/* Nova 3, microNOVA, and Nova 4 */
#define ISA_NOVA4	5	/* Nova 4 */
#define ISA_uNOVA	6	/* microNOVA */

struct eclipse_insn {
  char name[5] ATTRIBUTE_NONSTRING;	/* 5-character names are NOT terminated by a '\0'.  */
  unsigned char ifmt;			/* one of IFMT_* */
  unsigned short opcode;
  unsigned char isa_level;		/* one of ISA_* */
  unsigned char _unused;
};

extern const struct eclipse_insn eclipse_insns[];
extern const unsigned int eclipse_nr_insns;
extern const struct eclipse_insn *eclipse_lookup_insn (const char *name, size_t len);

#define DEV_ALIAS	128	/* secondary alias for another name */

struct eclipse_device {
    unsigned char code;		/* [0,077] */
    char name[6];
    unsigned char isa_level;	/* (one of ISA_*) | (DEV_ALIAS or 0) */
};

extern const struct eclipse_device eclipse_devices[];
extern const unsigned int eclipse_nr_devices;
extern int eclipse_lookup_device (const char *name, size_t len);

extern bool eclipse_isa_matches (unsigned char want, unsigned char isa);

#endif /* _OPCODE_ECLIPSE_H_ */
