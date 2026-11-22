/* Disassembly support for the DG Eclipse/Nova processors.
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
#include "disassemble.h"
#include "opcode/eclipse.h"
#include "opintl.h"
#include "libiberty.h"

struct eclipse_private_data {
  /* Selects ISA level.  */
  unsigned char isa_level;

  /* Maps 16-bit instructions to indices in eclipse_insns[].  */
  unsigned short insn[65536];

  /* Maps 6-bit device codes to indices in eclipse_devices[].  */
  unsigned char device[64];
};

static const struct {
  const char *name;
  unsigned char val;
  const char *description;
} eclipse_options[] = {
  { "nova", ISA_NOVA, "only recognize NOVA opcodes and devices" },
  { "nova3", ISA_NOVA3, "only recognize NOVA 3 opcodes and devices" },
  { "nova4", ISA_NOVA4, "only recognize NOVA 4 opcodes and devices" },
  { "micronova", ISA_uNOVA, "only recognize microNOVA opcodes and devices" },
  { "eclipse", ISA_ECLIPSE, "only recognize ECLIPSE opcodes and devices (default)" },
};

static void
parse_eclipse_disassembler_option (struct eclipse_private_data *priv, const char *option, unsigned int len)
{
  unsigned int i;

  for (i = 0; i < ARRAY_SIZE (eclipse_options); ++i)
    if (strncmp (eclipse_options[i].name, option, len) == 0
	&& strlen (eclipse_options[i].name) == len)
      {
	priv->isa_level = eclipse_options[i].val;
	return;
      }

  opcodes_error_handler (_("unrecognized disassembler option: %.*s"), len, option);
}

static void
parse_eclipse_disassembler_options (struct disassemble_info *info)
{
  const char *options;
  struct eclipse_private_data *priv;

  options = info->disassembler_options;
  priv = (struct eclipse_private_data *) info->private_data;
  if (options == NULL || priv == NULL)
    return;

  while (*options != '\0' )
    {
      const char *comma;
      size_t len;

      comma = strchr (options, ',');
      if (comma)
	len = comma - options;
      else
	len = strlen (options);

      parse_eclipse_disassembler_option (priv, options, len);

      if (comma == NULL)
	break;

      options += len + 1;
    }

  /* To avoid repeated parsing of these options, we remove them here.  */
  info->disassembler_options = NULL;
}

void
print_eclipse_disassembler_options (FILE *stream)
{
  unsigned int i, max_len;

  fprintf (stream, _("\n\
The following DG Eclipse/Nova specific disassembler options are supported for use\n\
with the -M switch (multiple options should be separated by commas):\n"));

  max_len = 0;
  for (i = 0; i < ARRAY_SIZE (eclipse_options); ++i)
    {
      unsigned int len = strlen (eclipse_options[i].name);
      if (len > max_len)
	max_len = len;
    }

  for (i = 0; i < ARRAY_SIZE (eclipse_options); ++i)
    fprintf (stream,  "  %s%*c  %s\n",
	     eclipse_options[i].name,
	     (int)(max_len - strlen (eclipse_options[i].name)), ' ',
	     _(eclipse_options[i].description));
}

static void
do_expand0 (const struct eclipse_insn *insn, struct eclipse_private_data *priv, unsigned short opcode)
{
  unsigned short index, index2;

  index = (unsigned short) (insn - eclipse_insns);
  index2 = priv->insn[opcode];
  if (index2 != (unsigned short) -1)
    {
      const struct eclipse_insn *insn2;

      insn2 = &eclipse_insns[index2];
      fprintf (stderr, "expand0: opcode 0x%04x maps to insns %u(%.*s) and %u(%.*s)\n",
	       opcode,
	       index2, (int) sizeof (insn2->name), insn2->name,
	       index, (int) sizeof (insn->name), insn->name);
    }

  priv->insn[opcode] = index;
}

static void
expand0 (const struct eclipse_insn *insn, struct eclipse_private_data *priv)
{
  do_expand0 (insn, priv, insn->opcode);
}

static void
do_expand1 (const struct eclipse_insn *insn, struct eclipse_private_data *priv, unsigned short mask)
{
  if (insn->opcode & mask)
    fprintf (stderr, "expand: insn %u(%.*s) preloads generated bits\n",
	     (unsigned) (insn - eclipse_insns), (int) sizeof (insn->name), insn->name);
  do_expand0 (insn, priv, insn->opcode | mask);
}

static void
expand1 (const struct eclipse_insn *insn,
	 struct eclipse_private_data *priv,
	 unsigned int width, unsigned int upshift)
{
  unsigned int n, i;

  n = 1 << width;
  for (i = 0; i < n; ++i)
    {
      unsigned short index, mask, opcode;

      index = insn - eclipse_insns;
      opcode = insn->opcode;
      mask = i << upshift;

      if (opcode & mask)
	fprintf (stderr, "expand1: insn %.*s # %u preloads generated bits\n",
		 (int) sizeof (insn->name), insn->name, index);

      opcode |= mask;
      if (priv->insn[opcode] != (unsigned short) -1)
	fprintf (stderr, "expand1: opcode 0x%04x maps to insns %u and %u\n",
		 opcode, priv->insn[opcode], index);

      priv->insn[opcode] = index;
    }
}

static void
expand2 (const struct eclipse_insn *insn,
	 struct eclipse_private_data *priv,
	 unsigned int width1, unsigned int upshift1,
	 unsigned int width2, unsigned int upshift2)
{
    unsigned int n1, n2, i1, i2;

    n1 = 1 << width1;
    n2 = 1 << width2;
    for (i1 = 0; i1 < n1; ++i1)
      {
	unsigned short mask1;

	mask1 = i1 << upshift1;

	for (i2 = 0; i2 < n2; ++i2)
	{
	  unsigned short mask2;

	  mask2 = i2 << upshift2;

	  if (mask1 & mask2)
	    fprintf (stderr, "expand: insn %u(%.*s) generated fields intersect\n",
		     (unsigned) (insn - eclipse_insns), (int) sizeof (insn->name), insn->name);

	  do_expand1 (insn, priv, mask1 | mask2);
	}
      }
}

static void
expand (const struct eclipse_insn *insn, struct eclipse_private_data *priv)
{
  switch (insn->ifmt)
    {
      case IFMT_NONE:
      case IFMT_EAXNX:
      case IFMT_I16X:
	expand0 (insn, priv);
	return;

      case IFMT_EA:			/* 11-bit wide [@]disp[,index] in the low bits */
	expand1 (insn, priv, 11, 0);
	return;


      case IFMT_EAX:			/* 2-bit wide index in standard index field */
	expand1 (insn, priv, 2, 8);
	return;

      case IFMT_EAXF:			/* 2-bit wide index in standard acd field */
      case IFMT_AC:			/* 2-bit wide AC in standard acd field */
      case IFMT_ACIX:			/* 2-bit wide AC in standard acd field */
	expand1 (insn, priv, 2, 11);
	return;

      case IFMT_ACEA:			/* 13-bit wide ac,[@]disp[,index] in the low bits */
	expand1 (insn, priv, 13, 0);
	return;

      case IFMT_IOFD:			/* 8-bit wide [f] device in the low bits */
      case IFMT_IOTD:			/* 8-bit wide [t] device in the low bits */
	expand1 (insn, priv, 8, 0);
	return;

      case IFMT_ACEAXF:			/* 4-bit wide acd,index with index in acs field */
      case IFMT_ACI4:			/* 4-bit wide imm4,acd with imm4 in acs field */
      case IFMT_AC2NC:			/* 4-bit wide acs,acd */
      case IFMT_AC2CLM:			/* 4-bit wide acs,acd */
	expand1 (insn, priv, 4, 11);
	return;

      case IFMT_AC2T:			/* 11-bit wide acs,acd,imm7 */
	expand1 (insn, priv, 11, 4);
	return;

      case IFMT_AC2XOP:			/* 9-bit wide acs,acd,imm5 */
	expand1 (insn, priv, 9, 6);
	return;

      case IFMT_ACEAX:			/* ac and index in two separate 2-bit fields */
      case IFMT_ACEAXNI:		/* ac and index in two separate 2-bit fields */
      case IFMT_AC2N4B:			/* acs,acd with acs in standard index */
	expand2 (insn, priv, 2, 11, 2, 8);
	return;

      case IFMT_AC2:			/* [c][sh][#] acs,acd[,skip] in two fields */
	expand2 (insn, priv, 4, 11, 8, 0);
	return;

      case IFMT_AC2XOP1:		/* acs,acd,imm4 in two fields */
	expand2 (insn, priv, 4, 11, 4, 6);
	return;  

      case IFMT_IOFAD:			/* [f] ac,device in two fields */
	expand2 (insn, priv, 2, 11, 8, 0);
	return;
    }
}

void
disassemble_init_eclipse (struct disassemble_info *info)
{
  struct eclipse_private_data *priv;
  unsigned int nr_insns, nr_devices, i;

  if (info->private_data)
    return;

  priv = malloc (sizeof *priv);
  memset (priv, -1, sizeof *priv);
  priv->isa_level = ISA_ECLIPSE;
  info->private_data = priv;

  parse_eclipse_disassembler_options (info);

  nr_insns = eclipse_nr_insns;
  for (i = 0; i < nr_insns; ++i)
    {
      const struct eclipse_insn *insn = &eclipse_insns[i];

      if (! eclipse_isa_matches (priv->isa_level, insn->isa_level))
	continue;

      expand (insn, priv);
    }

  nr_devices = eclipse_nr_devices;
  for (i = 0; i < nr_devices; ++i)
    {
      const struct eclipse_device *device = &eclipse_devices[i];

      if (! eclipse_isa_matches (priv->isa_level, device->isa_level))
	continue;

      priv->device[device->code] = i;
    }
}

static int
eclipse_read_byte (struct disassemble_info *info, bfd_vma memaddr, bfd_byte *dst)
{
  int status;

  status = info->read_memory_func (memaddr, dst, 1, info);
  if (status != 0)
    info->memory_error_func (status, memaddr, info);
  return status;
}

int
print_insn_eclipse (bfd_vma memaddr, struct disassemble_info *info)
{
  /* FIXME */
  (void)memaddr;
  (void)info;
  bfd_byte unused;
  (void)eclipse_read_byte(info, memaddr, &unused);
  (void)unused;
  return 0;
#if 0
  const struct cdp1802_private_data *priv;
  const struct cdp1802_opcode *opcode;
  int nr_bytes;
  unsigned char opcode_byte;
  unsigned char opcode_ix;
  bfd_byte insn[2], imm[2];

  parse_cdp1802_disassembler_options (info);

  if (cdp1802_read_byte (info, memaddr + 0, &insn[0]))
    return 0;

  priv = (struct cdp1802_private_data *) info->private_data;
  if (insn[0] == 0x68)
    {
      if (priv->isa_level == ISA_1802)
	{
	  info->fprintf_func (info->stream, ".byte\t0x%02x", insn[0]);
	  return 1;
	}
      if (cdp1802_read_byte (info, memaddr + 1, &insn[1]))
	return 0;
      opcode_byte = insn[1];
      opcode_ix = priv->index[256 + opcode_byte];
      if (opcode_ix == 0xff)
	{
	  info->fprintf_func (info->stream, ".byte\t0x%02x, 0x%02x", insn[0], insn[1]);
	  return 2;
	}
      nr_bytes = 2;
    }
  else
    {
      opcode_byte = insn[0];
      opcode_ix = priv->index[opcode_byte];
      nr_bytes = 1;
    }

  opcode = &cdp1802_opcodes[opcode_ix];

  if (opcode->operand_flags & (OPND_IMM1 | OPND_IMM2))
    {
      if (cdp1802_read_byte (info, memaddr + nr_bytes, &imm[0]))
	return 0;
      ++nr_bytes;
    }
  if (opcode->operand_flags & OPND_IMM2)
    {
      if (cdp1802_read_byte (info, memaddr + nr_bytes, &imm[1]))
	return 0;
      ++nr_bytes;
    }

  info->fprintf_func (info->stream, "%.*s", 4, opcode->name);

  if (opcode->operand_flags & (OPND_N | OPND_PORT))
    {
      unsigned char mask;

      mask = (opcode->operand_flags & OPND_PORT) ? 7 : 15;
      info->fprintf_func (info->stream, "\t%u", opcode_byte & mask);
    }

  if (opcode->operand_flags & (OPND_IMM1 | OPND_IMM2))
    {
      char pfx;
      unsigned short val;

      pfx = (opcode->operand_flags & (OPND_N | OPND_PORT)) ? ',' : '\t';

      if (opcode->operand_flags & OPND_IMM2)
	val = (imm[0] << 8) | imm[1];
      else
	val = imm[0];

      info->fprintf_func (info->stream, "%c%#x", pfx, val);
    }

  return nr_bytes;
#endif
}
