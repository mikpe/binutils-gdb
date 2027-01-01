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

struct eclipse_private_data
{
  /* Selects ISA level.  */
  unsigned char isa_level;

  /* Maps 16-bit instructions to indices in eclipse_insns[].  */
  unsigned short insn[65536];

  /* Maps 6-bit device codes to indices in eclipse_devices[].  */
  unsigned char device[64];
};

static const struct
{
  const char *name;
  unsigned char val;
  const char *description;
} eclipse_options[] =
{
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

      if (insn->priority < insn2->priority)
	return;

      if (insn->priority == insn2->priority)
	{
	  fprintf (stderr, "expand0: opcode 0x%04x (%s @ %u) already maps to %s @ %u\n",
		   opcode, insn->name, index, insn2->name, index2);
	  abort ();
	}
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
    {
      fprintf (stderr, "do_expand1: insn %s @ %u preloads generated bits\n",
	       insn->name, (unsigned int) (insn - eclipse_insns));
      abort ();
    }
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
    do_expand1 (insn, priv, i << upshift);
}

static void
expand4 (const struct eclipse_insn *insn,
	 struct eclipse_private_data *priv,
	 unsigned int width1, unsigned int upshift1,
	 unsigned int width2, unsigned int upshift2,
	 unsigned short skip2_mask, unsigned short skip2_val)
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

	  if ((mask2 & skip2_mask) == skip2_val)
	    continue;

	  if (mask1 & mask2)
	    {
	      fprintf (stderr, "expand4: insn %s @ %u generated fields intersect\n",
		       insn->name, (unsigned int) (insn - eclipse_insns));
	      abort ();
	    }

	  do_expand1 (insn, priv, mask1 | mask2);
	}
    }
}

static void
expand2 (const struct eclipse_insn *insn,
	 struct eclipse_private_data *priv,
	 unsigned int width1, unsigned int upshift1,
	 unsigned int width2, unsigned int upshift2)
{
  unsigned short skip2_mask, skip2_val;

  /* Don't skip any values in field 2.  */
  skip2_mask = 0;
  skip2_val = 1;

  expand4 (insn, priv, width1, upshift1, width2, upshift2, skip2_mask, skip2_val);
}

/* AC2 opcodes with no-load and never-skip are no-ops in the original Nova.
   On Eclipse and Nova3/Nova4/microNOVA they are claimed by new instructions.  */
static void
expand_ac2 (const struct eclipse_insn *insn, struct eclipse_private_data *priv)
{
  unsigned short skip2_mask, skip2_val;

  if (priv->isa_level == ISA_NOVA)
    {
      /* Don't skip any values in field 2.  */
      skip2_mask = 0;
      skip2_val = 1;
    }
  else
    {
      skip2_mask = 0x000F;	/* mask for the load/noload and skip fields */
      skip2_val  = 0x0008;	/* no-load and never-skip: do not claim this opcode */
    }

  expand4 (insn, priv, 4, 11, 8, 0, skip2_mask, skip2_val);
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

      case IFMT_EAXFD:			/* 2-bit wide index in standard acd field */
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
	expand_ac2 (insn, priv);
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

      if (! eclipse_isa_member (insn->isa_level, priv->isa_level))
	continue;

      expand (insn, priv);
    }

  nr_devices = eclipse_nr_devices;
  for (i = 0; i < nr_devices; ++i)
    {
      const struct eclipse_device *device = &eclipse_devices[i];

      if (! eclipse_isa_member (device->isa_level, priv->isa_level))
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

static int
eclipse_read_uint16_be (struct disassemble_info *info, bfd_vma memaddr, uint16_t *dst)
{
  unsigned char octets[2];
  int status;

  status = info->read_memory_func (memaddr, octets, 2, info);
  if (status != 0)
    {
      info->memory_error_func (status, memaddr, info);
      return status;
    }
  *dst = (octets[0] << 8) | octets[1];
  return 0;
}

static inline unsigned int
eclipse_sign_extend (unsigned int value, unsigned int width)
{
  unsigned int signbit = 1U << (width - 1);
  unsigned int mask = (signbit << 1) - 1;
  return ((value & mask) ^ signbit) - signbit;
}

int
print_insn_eclipse (bfd_vma memaddr, struct disassemble_info *info)
{
  const struct eclipse_private_data *priv;
  uint16_t opcode, word1, word2;
  unsigned short index;
  int nr_bytes;
  const unsigned char *opnd_descs;
  bool first_opnd;
  const struct eclipse_insn *insn;
  int disp;
  unsigned int disp_width;

  parse_eclipse_disassembler_options (info);
  priv = (struct eclipse_private_data *) info->private_data;

  /* Handle test cases that disassemble non-code.  */
  if (memaddr & 1)
    {
      bfd_byte byte;

      if (eclipse_read_byte (info, memaddr, &byte))
	return 0;
      info->fprintf_func (info->stream, ".byte\t0x%02x", byte);
      return 1;
    }

  /* Get the opcode word and corresponding insn.  */
  if (eclipse_read_uint16_be (info, memaddr, &opcode))
    return 0;
  index = priv->insn[opcode];
  if (index >= eclipse_nr_insns)
    {
      info->fprintf_func (info->stream, ".word\t0x%04x ; bad\n", opcode);
      return 2;
    }
  insn = &eclipse_insns[index];

  /* Get 0, 1, or 2 additional words from the instruction stream.  */
  switch (insn->ifmt)
    {
    case IFMT_AC2CLM:
      {
	unsigned int acs = (opcode >> 13) & 3;
	unsigned int acd = (opcode >> 11) & 3;

	if (acs == acd)
	  {
	    if (eclipse_read_uint16_be (info, memaddr + 2, &word1)
		|| eclipse_read_uint16_be (info, memaddr + 4, &word2))
	      return 0;
	    nr_bytes = 6;
	  }
	else
	  nr_bytes = 2;

	break;
      }

    case IFMT_EAX:
    case IFMT_EAXFD:
    case IFMT_EAXNX:
    case IFMT_ACEAX:
    case IFMT_ACEAXNI:
    case IFMT_ACEAXF:
    case IFMT_ACIX:
    case IFMT_I16X:
      if (eclipse_read_uint16_be (info, memaddr + 2, &word1))
	return 0;
      nr_bytes = 4;
      break;

    default:
      nr_bytes = 2;
      break;
    }

  info->fprintf_func (info->stream, "%s", insn->name);

  opnd_descs = eclipse_opnd_descs[insn->ifmt];
  first_opnd = true;

  /* A <disp> that is followed by a zero-page <index> is unsigned,
     otherwise signed.  The <disp> could peek ahead, but there are
     multiple variations of both <disp> and <index>.  Instead we
     make <disp> only record the displacement without printing it,
     and <index> print it as signed or unsigned.

     The exception is <disp15> in IFMT_EAXNX which isn't followed by
     <index>: there <disp> does print it.  */
  disp = 0;
  disp_width = 0;

  for (;; first_opnd = false)
    {
      unsigned char desc;

      desc = *opnd_descs++;

      /* Maybe output a separator.  */
      switch (desc & 0x0f)
	{
	case OPND_END:
	case OPND_INDEX:
	case OPND_SKIP:
	  break;

	default:
	  info->fprintf_func (info->stream, "%c", first_opnd ? '\t' : ',');
	  break;
	}

      /* Then output the operand.  */
      switch (desc & 0x0f)
	{
	case OPND_END:
	  break;

	case OPND_AC:
	  {
	    unsigned int shift = 0;

	    switch (desc & (MOD_ACS | MOD_ACD))
	      {
	      case MOD_ACS:
		shift = 13;
		break;
	      case MOD_ACD:
		shift = 11;
		break;
	      case MOD_N4B:
		shift = 6;
		break;
	      }
	    info->fprintf_func (info->stream, "%u", (opcode >> shift) & 3);
	  }
	  continue;

	case OPND_INDEX:
	  {
	    unsigned int shift;
	    unsigned int ix;

	    if (desc & MOD_ACS)
	      shift = 13;
	    else if (desc & MOD_ACD)
	      shift = 11;
	    else
	      shift = 8;
	    ix = (opcode >> shift) & 3;
	    if (ix == 0)	/* zero-page, unsigned */
	      info->fprintf_func (info->stream, "%u,%u", disp & ((1 << disp_width) - 1), ix);
	    else		/* signed */
	      info->fprintf_func (info->stream, "%d,%u", disp, ix);
	  }
	  continue;

	case OPND_SKIP:
	  {
	    static const char skip_str[8-1][4] =
	      {
		[1-1] = "skp",
		[2-1] = "szc",
		[3-1] = "snc",
		[4-1] = "szr",
		[5-1] = "snr",
		[6-1] = "sez",
		[7-1] = "sbn",
	      };
	    unsigned int skip_val;

	    skip_val = opcode & 7;
	    if (skip_val)
	      info->fprintf_func (info->stream, ",%s", skip_str[skip_val - 1]);
	  }
	  continue;

	case OPND_DISP16:
	  disp = eclipse_sign_extend (word1, 16);
	  disp_width = 16;
	  continue;

	case OPND_DISP15:
	  if (word1 & (1 << 15))
	    info->fprintf_func (info->stream, "@");
	  if (insn->ifmt == IFMT_EAXNX)		/* no <index>, print <disp> immediately */
	    info->fprintf_func (info->stream, "%u", word1 & 0x7FFF);
	  else					/* <index> follows, sign-extend and save */
	    {
	      disp = eclipse_sign_extend (word1, 15);
	      disp_width = 15;
	    }
	  continue;

	case OPND_DISP8:
	  if (opcode & (1 << 10))
	    info->fprintf_func (info->stream, "@");
	  disp = eclipse_sign_extend (opcode, 8);
	  disp_width = 8;
	  continue;

	case OPND_IMM16:
	  info->fprintf_func (info->stream, "%u", word1);
	  continue;

	case OPND_IMM7:
	  info->fprintf_func (info->stream, "%u", (opcode >> 4) & 0x3F);
	  continue;

	case OPND_IMM5:
	  info->fprintf_func (info->stream, "%u", (opcode >> 6) & 0x1F);
	  continue;

	case OPND_IMM4:
	  info->fprintf_func (info->stream, "%u", (opcode >> 6) & 0x0F);
	  continue;

	case OPND_N4:
	  info->fprintf_func (info->stream, "%u", ((opcode >> 13) & 0x3) + 1);
	  continue;

	case OPND_DEV:
	  /* FIXME: find available name for the device */
	  info->fprintf_func (info->stream, "%#03o", opcode & 0x3F);
	  continue;
	}

      break;
    }

  if (nr_bytes == 6)
    {
      info->fprintf_func (info->stream, ".word\t0x%04x\n", word1);
      info->fprintf_func (info->stream, ".word\t0x%04x\n", word2);
    }

  return nr_bytes;
}
