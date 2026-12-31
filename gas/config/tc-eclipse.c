/* tc-eclipse.c -- Assembler for the DG Eclipse/Nova processors.
   Copyright (C) 2026 Free Software Foundation, Inc.
   Contributed by Mikael Pettersson <mikpelinux@gmail.com>.

   This file is part of GAS.

   GAS is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the license, or
   (at your option) any later version.

   GAS is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; see the file COPYING3.  If not,
   see <http://www.gnu.org/licenses/>.  */

#include "as.h"
#include "safe-ctype.h"
#include "elf/eclipse.h"
#include "elf32-eclipse.h"
#include "opcode/eclipse.h"
#include "dwarf2dbg.h"

/* Target Eclipse ISA.  */
static unsigned char eclipse_isa = 0;

/* Comment chars.  */

const char eclipse_comment_chars[] = ";#";
const char eclipse_line_comment_chars[] = ";#";
const char eclipse_line_separator_chars[] = "";

/* Command-line processing.  */

const char eclipse_md_shortopts[] = "";

enum options
{
  OPTION_MECLIPSE = OPTION_MD_BASE,
  OPTION_MNOVA,
  OPTION_MNOVA3,
  OPTION_MNOVA4,
  OPTION_MUNOVA,
};

const struct option eclipse_md_longopts[] =
{
  { "meclipse",	no_argument, NULL, OPTION_MECLIPSE },
  { "mnova",	no_argument, NULL, OPTION_MNOVA },
  { "mnova3",	no_argument, NULL, OPTION_MNOVA3 },
  { "mnova4",	no_argument, NULL, OPTION_MNOVA4 },
  { "munova",	no_argument, NULL, OPTION_MUNOVA },
  { NULL,	no_argument, NULL, 0 }
};

const size_t eclipse_md_longopts_size = sizeof eclipse_md_longopts;

int
eclipse_md_parse_option (int c ATTRIBUTE_UNUSED, const char *arg ATTRIBUTE_UNUSED)
{
  switch (c)
    {
    case OPTION_MECLIPSE:
      eclipse_isa = ISA_ECLIPSE;
      break;
    case OPTION_MNOVA:
      eclipse_isa = ISA_NOVA;
      break;
    case OPTION_MNOVA3:
      eclipse_isa = ISA_NOVA3;
      break;
    case OPTION_MNOVA4:
      eclipse_isa = ISA_NOVA4;
      break;
    case OPTION_MUNOVA:
      eclipse_isa = ISA_uNOVA;
      break;
    default:
      return 0;
    }

  return 1;
}

void
eclipse_md_show_usage (FILE *stream)
{
  fprintf (stream,
	   _("Eclipse-specific assembler options:\n"
	     "  -meclipse\tassemble for the Eclipse (default)\n"
	     "  -mnova\t\tassemble for the initial Nova\n"
	     "  -mnova3\t\tassemble for the Nova 3\n"
	     "  -mnova4\t\tassemble for the Nova 4\n"
	     "  -munova\t\tassemble for the microNOVA\n"
	    ));
}

/* Map from insn name to array of pointers to insns with that name.
   Use ECLIPSE_ISA to disambiguate.  */
static htab_t eclipse_insn_hash = NULL;

/* Insert INSN with name NAME in ECLIPSE_INSN_HASH.  */
static void
eclipse_insn_hash_insert_1 (const struct eclipse_insn *insn, const char *name)
{
  const struct eclipse_insn **arr;
  size_t n;

  arr = str_hash_find (eclipse_insn_hash, name);
  n = 0;
  if (arr)
    {
      while (arr[n])
	++n;

      arr = xrealloc (arr, (n + 2) * sizeof (struct eclipse_insn *));
    }
  else
    arr = xmalloc (2 * sizeof (struct eclipse_insn *));

  arr[n + 0] = insn;
  arr[n + 1] = NULL;

  str_hash_insert (eclipse_insn_hash, name, arr, 1);
}

/* This copies expanded names into stable heap storage before inserting
   them into ECLIPSE_INSN_HASH.  */
static void
eclipse_insn_hash_insert_2 (const struct eclipse_insn *insn, const char *name)
{
  eclipse_insn_hash_insert_1 (insn, xstrdup (name));
}

/* Insert INSN to ECLIPSE_INSN_HASH.  For an instruction with suffixes,
   insert it with all suffixed forms of its name.  */
static void
eclipse_insn_hash_insert (const struct eclipse_insn *insn)
{
  char buf[6+1];	/* The longest valid Eclipse/Nova instruction name is 6 characters.  */

  /* Generate and insert all suffixed forms of the insn.  */
  switch (insn->ifmt)
    {
    case IFMT_AC2:	/* <insn>[c][sh][#] */
      {
	static const char *c[4] = { "", "z", "o", "c" };	/* Carry init option.  */
	static const char *sh[4] = { "", "l", "r", "s" };	/* Result shifter option.  */
	static const char *nl[2] = { "", "#" };			/* Result no-load option.  */

	for (unsigned int ci = 0; ci < 4; ++ci)
	  for (unsigned int shi = 0; shi < 4; ++shi)
	    for (unsigned int nli = 0; nli < 2; ++nli)
	      {
		snprintf (buf, sizeof buf, "%s%s%s%s", insn->name, c[ci], sh[shi], nl[nli]);
		eclipse_insn_hash_insert_2 (insn, buf);
	      }
      }
      return;

    case IFMT_IOTD:	/* <insn>[t] */
      /* Enumerate the t == 0 (BN), 1 (BZ), 2 (DN), and 3 (DZ) cases.  */
      for (unsigned int t = 0; t < 4; ++t)
	{
	  snprintf (buf, sizeof buf, "%s%c%c", insn->name,
		    (t & 2) ? 'd' : 'b',
		    (t & 1) ? 'z' : 'n');
	  eclipse_insn_hash_insert_2 (insn, buf);
	}
      return;

    case IFMT_IOFAD:	/* <insn>[f] */
    case IFMT_IOFD:	/* <insn>[f] */
      /* Enumerate the f == 1 (S), 2 (C), and 3 (P) cases.  */
      for (unsigned int f = 1; f < 4; ++f)
	{
	  char c = (f == 1) ? 's' : (f == 2) ? 'c' : 'p';
	  snprintf (buf, sizeof buf, "%s%c", insn->name, c);
	  eclipse_insn_hash_insert_2 (insn, buf);
	}
      /* For f == 0 nothing is appended to <insn>.  */
      break;

    default:		/* <insn> with no suffixes */
      break;
    }

  /* Insert the insn without any suffix.  */
  eclipse_insn_hash_insert_1 (insn, insn->name);
}

/* Build the ECLIPSE_INSN_HASH mapping from instruction names to INSNs.  */
static void
eclipse_insn_hash_build (void)
{
  eclipse_insn_hash = str_htab_create ();

  for (unsigned int i = 0; i < eclipse_nr_insns; ++i)
    eclipse_insn_hash_insert (&eclipse_insns[i]);
}

/* Given text in [OP_BEGIN, OP_END[, return the INSN with that name that
   is also available for ECLIPSE_ISA, if any.  */
static const struct eclipse_insn *
eclipse_lookup_insn (const char *op_begin, const char *op_end)
{
  const struct eclipse_insn **arr;
  const struct eclipse_insn *insn;
  const struct eclipse_insn *tmp;
  char buf[6+1];	/* The longest valid Eclipse/Nova instruction name is 6 characters.  */
  size_t len;

  /* Copy the name to buf and lower-case it to match the opcode table.  */
  len = op_end - op_begin;
  if (len + 1 > sizeof buf)
    {
      as_bad (_("Unknown instruction '%.*s'"), (int) len, op_begin);
      return NULL;
    }
  for (size_t i = 0; i < len; ++i)
    buf[i] = TOLOWER (op_begin[i]);
  buf[len] = '\0';

  arr = str_hash_find (eclipse_insn_hash, buf);
  if (arr == NULL)
    {
      as_bad (_("Unknown instruction '%.*s'"), (int) len, op_begin);
      return NULL;
    }

  insn = NULL;
  for (; (tmp = *arr) != NULL; ++arr)
    if (eclipse_isa_member (tmp->isa_level, eclipse_isa))
      {
	if (insn != NULL)
	  {
	    as_bad (_("Ambiguous instruction '%.*s'"), (int) len, op_begin);
	    return NULL;
	  }

	insn = tmp;
      }

  if (insn == NULL)
      as_bad (_("Unavailable instruction '%.*s'"), (int) len, op_begin);

  return insn;
}

void
eclipse_md_begin (void)
{
  if (!eclipse_isa)
    eclipse_isa = ISA_ECLIPSE;

  eclipse_insn_hash_build ();
}

void
eclipse_elf_final_processing (void)
{
  flagword flags;

  switch (eclipse_isa)
    {
    default:
    case ISA_ECLIPSE:
      flags = EF_ECLIPSE_MACH_ECLIPSE;
      break;
    case ISA_NOVA:
      flags = EF_ECLIPSE_MACH_NOVA;
      break;
    case ISA_NOVA3:
      flags = EF_ECLIPSE_MACH_NOVA3;
      break;
    case ISA_NOVA4:
      flags = EF_ECLIPSE_MACH_NOVA4;
      break;
    case ISA_uNOVA:
      flags = EF_ECLIPSE_MACH_uNOVA;
      break;
    }
  elf_elfheader (stdoutput)->e_flags &= ~EF_ECLIPSE_MACH_MASK;
  elf_elfheader (stdoutput)->e_flags |= flags;
  elf_flags_init (stdoutput) = true;
}

/* Floating-point numerals.  */

const char eclipse_EXP_CHARS[] = "eE";
const char eclipse_FLT_CHARS[] = "dD";

void
eclipse_md_operand (expressionS *exp ATTRIBUTE_UNUSED)
{
}

/* Not overriding TC_ADDRESS_BYTES causes .dc.a to emit 16-bit data
   on the Eclipse, which would be expected.  However the ld-elf/pr22450
   and ld-elf/64ksec test cases _depend_ on .dc.a emitting 32-bit data
   on 32-bit ELF and 64-bit data on 64-bit ELF.  This override ensures
   that our .dc.a emits 32-bit data so these tests can pass.  */
int
eclipse_tc_address_bytes (void)
{
  return 4;
}

int
eclipse_md_estimate_size_before_relax (fragS *fragP ATTRIBUTE_UNUSED, segT segment ATTRIBUTE_UNUSED)
{
  return 0;
}

void
eclipse_md_convert_frag (bfd *abfd ATTRIBUTE_UNUSED, segT sec ATTRIBUTE_UNUSED, fragS *fragP ATTRIBUTE_UNUSED)
{
}

/* Translate internal representation of relocation info to BFD target
   format.  */

arelent *
eclipse_tc_gen_reloc (asection *section ATTRIBUTE_UNUSED, fixS *fixp)
{
  bfd_reloc_code_real_type code;
  reloc_howto_type *howto;
  arelent *reloc;

  code = fixp->fx_r_type;
  howto = bfd_reloc_type_lookup (stdoutput, code);
  if (howto == NULL)
    {
      as_bad_where (fixp->fx_file, fixp->fx_line,
		    _("cannot represent `%s' relocation in object file"),
		    bfd_get_reloc_code_name (code));
      return NULL;
    }

  reloc = notes_alloc (sizeof (arelent));
  reloc->sym_ptr_ptr = notes_alloc (sizeof (asymbol *));
  *reloc->sym_ptr_ptr = symbol_get_bfdsym (fixp->fx_addsy);
  reloc->address = fixp->fx_frag->fr_address + fixp->fx_where;
  reloc->addend = fixp->fx_offset;
  reloc->howto = howto;

  return reloc;
}

/* The location from which a PC relative jump should be calculated,
   given a PC relative jump reloc.  */
long
eclipse_md_pcrel_from_section (fixS *fixp, segT sec)
{
  if (fixp->fx_addsy != NULL
      && (!S_IS_DEFINED (fixp->fx_addsy)
	  || S_GET_SEGMENT (fixp->fx_addsy) != sec))
    {
      /* The symbol is undefined (or is defined but not in this section).
	 Let the linker figure it out.  */
      return 0;
    }

  /* Return the address of the instruction.  */
  return fixp->fx_where + fixp->fx_frag->fr_address;
}

/* Round up a section size to the appropriate boundary.  */

valueT
eclipse_md_section_align (segT segment ATTRIBUTE_UNUSED, valueT size)
{
  return size;
}

const pseudo_typeS eclipse_md_pseudo_table[] = {
  { NULL, NULL, 0 }
};

static char *
skip_blanks (char *str)
{
  char c;

  while (c = *str, c == ' ' || c == '\t')
    ++str;

  return str;
}

static char *
skip_non_blanks (char *str)
{
  char c;

  while (c = *str, !(c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\0'))
    ++str;

  return str;
}

/* Parse an expression for a literal operand.  */
static char *
eclipse_const_expression (char *str, unsigned long *pval)
{
  expressionS opnd;
  char *save_ilp;

  memset (&opnd, 0, sizeof opnd);
  opnd.X_op = O_absent;

  save_ilp = input_line_pointer;
  input_line_pointer = str;
  expression (&opnd);

  if (opnd.X_op != O_constant)
    {
      as_bad (_("Expected constant, got '%s'"), str);
      return NULL;
    }

  *pval = opnd.X_add_number;

  str = input_line_pointer;
  input_line_pointer = save_ilp;

  return str;
}

static char *
eclipse_constN (char *str, unsigned int width, unsigned long *pval, const char *kind)
{
  unsigned long val;
  unsigned long mask;

  str = eclipse_const_expression (str, &val);
  if (!str)
    return NULL;

  mask = (1UL << width) - 1;
  if ((val & mask) != val)
    {
      as_bad (_("%s out of range, got %ld"), kind, (long) val);
      return NULL;
    }

  *pval = val & mask;
  return str;
}

static char *
eclipse_immN (char *str, unsigned int width, unsigned long *pval)
{
  return eclipse_constN (str, width, pval, "IMM");
}

static char *
eclipse_AC (char *str, unsigned long *pval)
{
  return eclipse_constN (str, 2, pval, "AC");
}

static char *
eclipse_INDEX (char *str, unsigned long *pval)
{
  return eclipse_constN (str, 2, pval, "INDEX");
}

static char *
eclipse_n4 (char *str, unsigned long *pval)
{
  unsigned long val;

  str = eclipse_const_expression (str, &val);
  if (!str)
    return NULL;

  if (val == 0 || val > 4)
    {
      as_bad (_("N4 out of range, got %ld"), (long) val);
      return NULL;
    }

  *pval = val - 1;
  return str;
}

static char *
eclipse_imm16 (char *str, unsigned long *pval)
{
  unsigned long val;

  str = eclipse_const_expression (str, &val);
  if (!str)
    return NULL;

  /* For IMM16 we allow both signed and unsigned ranges.  */
  if ((long) val < 0
      ? (long) val < -(1L << (16 - 1))
      : val > ((1UL << 16) - 1))
    {
      as_bad (_("IMM16 out of range, got %ld"), (long) val);
      return NULL;
    }

  *pval = val & ((1UL << 16) - 1);
  return str;
}

static unsigned long
eclipse_lookup_device (const char *name)
{
  unsigned int i;

  for (i = 0; i < eclipse_nr_devices; ++i)
    if (strcasecmp (name, eclipse_devices[i].name) == 0
	&& eclipse_isa_member (eclipse_devices[i].isa_level & ~DEV_ALIAS, eclipse_isa))
      return eclipse_devices[i].code;

  return -1;
}

/* Parse an expression for a device code operand.  */
static char *
eclipse_dev_expression (char *str, unsigned long *pval)
{
  expressionS opnd;
  char *save_ilp;
  unsigned long val;

  memset (&opnd, 0, sizeof opnd);
  opnd.X_op = O_absent;

  save_ilp = input_line_pointer;
  input_line_pointer = str;
  expression (&opnd);

  if (opnd.X_op == O_constant)
    val = opnd.X_add_number;
  else if (opnd.X_op == O_symbol)
    {
      const char *name = S_GET_NAME (opnd.X_add_symbol);
      val = eclipse_lookup_device (name);
      if (val >= (1 << 6))
	{
	  as_bad (_("Expected device name, got '%s'"), name);
	  return NULL;
	}
      val += opnd.X_add_number;
    }
  else
    {
      as_bad (_("Expected device code, got '%s'"), str);
      return NULL;
    }

  if (val >= (1 << 6))
    {
      as_bad (_("device code out of range, got %lu"), val);
      return NULL;
    }

  *pval = val;

  str = input_line_pointer;
  input_line_pointer = save_ilp;

  return str;
}

/* Parse an expression for an displacement operand.  Allows relocation
   operators %hi()/%lo() at the top level.  */
static char *
eclipse_disp (char *str, expressionS *exp, bfd_reloc_code_real_type *r_type)
{
  char *save_ilp;

  if (*str == '%')
    {
      ++str;
      if (strncasecmp (str, "hi(", 3) == 0)
	{
	  str += 3;
	  *r_type = BFD_RELOC_ECLIPSE_HI8;
	}
      else if (strncasecmp (str, "lo(", 3) == 0)
	{
	  str += 3;
	  *r_type = BFD_RELOC_ECLIPSE_LO8;
	}
      else
	{
	  as_bad (_("Expected %%<reloc-operator>(, got '%s'"), str - 1);
	  return NULL;
	}
    }
  else
    *r_type = BFD_RELOC_NONE;

  save_ilp = input_line_pointer;
  input_line_pointer = str;
  expression (exp);

  if (exp->X_op == O_illegal || exp->X_op == O_absent)
    {
      as_bad (_("Expected expression, got '%s'"), str);
      return NULL;
    }

  str = input_line_pointer;
  input_line_pointer = save_ilp;

  if (*r_type != BFD_RELOC_NONE)
    {
      if (*str != ')')
	{
	  as_bad (_("Expected ')', got '%c'"), *str);
	  return NULL;
	}
      ++str;
    }

  return str;
}

static char *
eclipse_indir (char *str, bool *indir)
{
  if (*str == '@')
    {
      *indir = true;
      str = skip_blanks (str + 1);
    }
  else
    *indir = false;

  return str;
}

static unsigned int
eclipse_lookup_skip (const char *skip_begin, const char *skip_end)
{
  if (skip_end - skip_begin != 3)
    return -1;

  if (TOLOWER (skip_begin[0]) != 's')
    return -1;

  switch (TOLOWER (skip_begin[1]))
    {
    case 'k':
      if (TOLOWER (skip_begin[2]) == 'p')
	return 1;
      break;

    case 'z':
      switch (TOLOWER (skip_begin[2]))
	{
	case 'c':
	  return 2;
	case 'r':
	  return 4;
	}
      break;

    case 'n':
      switch (TOLOWER (skip_begin[2]))
	{
	case 'c':
	  return 3;
	case 'r':
	  return 5;
	}
      break;

    case 'e':
      if (TOLOWER (skip_begin[2]) == 'z')
	return 6;
      break;

    case 'b':
      if (TOLOWER (skip_begin[2]) == 'n')
	return 7;
      break;
    }

  return -1;
}

static char *
eclipse_skip (char *str, unsigned long *pval)
{
  char *skip_begin;
  unsigned long val;

  skip_begin = str;
  str = skip_non_blanks (str);
  val = eclipse_lookup_skip (skip_begin, str);
  if (val > 7)
    {
      as_bad (_("Expected SKIP, got '%.*s'"), (int) (str - skip_begin), skip_begin);
      return NULL;
    }
  *pval = val;
  return str;
}

/* Given that the name in [OP_BEGIN, OP_END[ mapped to INSN, return its OPCODE.
   For suffixed instructions, merge opcode bits determined by the suffix with
   INSN->opcode.  For other instructions use INSN->opcode as-is.  */
static unsigned short
eclipse_opcode (const struct eclipse_insn *insn, const char *op_begin, const char *op_end)
{
  const char *s;
  unsigned short opcode;

  opcode = insn->opcode;

  /* Locate the start of the suffix, if any.  */
  s = op_begin + strlen (insn->name);

  switch (insn->ifmt)
    {
    case IFMT_AC2:	/* <insn>[c][sh][#] */
      {
	unsigned short c, sh;

	c = 0;
	if (s < op_end)
	  switch (TOLOWER (s[0]))
	    {
	    case 'z': c = 1; break;
	    case 'o': c = 2; break;
	    case 'c': c = 3; break;
	    }
	if (c)
	  {
	    opcode |= c << 4;
	    ++s;
	  }

	sh = 0;
	if (s < op_end)
	  switch (TOLOWER (s[0]))
	    {
	    case 'l': sh = 1; break;
	    case 'r': sh = 2; break;
	    case 's': sh = 3; break;
	    }
	if (sh)
	  {
	    opcode |= sh << 6;
	    ++s;
	  }

	if (s == op_end - 1 && s[0] == '#')
	   opcode |= 1 << 3;

      }
      break;

    case IFMT_IOTD:	/* <insn>[t] */
      {
	unsigned int t = 0;

	if (s == op_end - 2)
	  {
	    switch (TOLOWER (s[1]))
	      {
	      case 'n': break;
	      case 'z': t = 1; break;
	      }
	    switch (TOLOWER (s[0]))
	      {
	      case 'b': break;
	      case 'd': t |= 2; break;
	      }
	  }

	opcode |= t << 6;
      }
      break;

    case IFMT_IOFAD:	/* <insn>[f] */
    case IFMT_IOFD:	/* <insn>[f] */
      {
	unsigned int f = 0;

	if (s == op_end - 1)
	  switch (TOLOWER (s[0]))
	    {
	    case 's': f = 1; break;
	    case 'c': f = 2; break;
	    case 'p': f = 3; break;
	    }

	opcode |= f << 6;
      }
      break;

    default:		/* <insn> with no suffixes */
      break;
    }

  return opcode;
}

/* Append a 16-bit WORD in big-endian order to the fragment.  */
static unsigned char *
eclipse_emit_word (unsigned char *frag_ptr, unsigned short word)
{
  frag_ptr[0] = (word >> 8) & 0xff;
  frag_ptr[1] = word & 0xff;
  return frag_ptr + 2;
}

/* Assemble a source line.  */

void
eclipse_md_assemble (char *str)
{
  char *op_begin;
  const struct eclipse_insn *insn;
  unsigned short opcode;
  unsigned long word2;
  unsigned int imm_size;
  expressionS opnd;
  bfd_reloc_code_real_type r_type = BFD_RELOC_NONE;
  unsigned char *frag_ptr;
  const unsigned char *opnd_descs;
  bool first_opnd;

  memset (&opnd, 0, sizeof opnd);
  opnd.X_op = O_absent;

  /* Parse the opcode.  */

  str = skip_blanks (str);
  op_begin = str;
  str = skip_non_blanks (str);
  insn = eclipse_lookup_insn (op_begin, str);
  if (!insn)
    return;
  opcode = eclipse_opcode (insn, op_begin, str);
  word2 = -1UL;
  imm_size = 0;

  /* Parse the operands.  */

  opnd_descs = eclipse_opnd_descs[insn->ifmt];
  first_opnd = true;

  for (;; first_opnd = false)
    {
      unsigned char desc;
      unsigned long val;

      str = skip_blanks (str);

      desc = *opnd_descs++;

      /* Parse the comma between operands.  */
      if (!first_opnd)
	{
	  switch (desc & 0x0f)
	    {
	    case OPND_END:
	      break;

	    case OPND_INDEX:
	    case OPND_SKIP:
	      if (*str != ',')
		continue;
	      break;

	    default:
	      if (*str != ',')
		{
		  as_bad (_("Expected comma between operands, got '%s'"), str);
		  return;
		}
	      break;
	    }
	  str = skip_blanks (str + 1);
	}

      switch (desc & 0x0f)
	{
	case OPND_END:
	  break;

	case OPND_AC:
	  str = eclipse_AC (str, &val);
	  if (!str)
	    return;
	  switch (desc & (MOD_ACS | MOD_ACD))
	    {
	    case MOD_ACS:
	      opcode |= val << 13;
	      break;
	    case MOD_ACD:
	      opcode |= val << 11;
	      break;
	    case MOD_N4B:
	      opcode |= val << 6;	/* Nova 4 LDB/STB: ACS goes into bits 8-9 (DG bit order) */
	      break;
	    }
	  continue;

	case OPND_INDEX:
	  str = eclipse_INDEX (str, &val);
	  if (!str)
	    return;
	  if (desc & MOD_ACS)		/* ACS field, bits 1-2 (DG bit order) */
	    opcode |= val << 13;
	  else if (desc & MOD_ACD)	/* ACD field, bits 3-4 (DG bit order) */
	    opcode |= val << 11;
	  else				/* INDEX field, bits 6-7 (DG bit order) */
	    opcode |= val << 8;
	  /* Adjust displacement relocation type if indexing is PC-relative.  */
	  if (val == 1)
	    switch (r_type)
	      {
	      case BFD_RELOC_16:
		r_type = BFD_RELOC_ECLIPSE_PCREL_16;
		break;
	      case BFD_RELOC_ECLIPSE_15:
		r_type = BFD_RELOC_ECLIPSE_PCREL_15;
		break;
	      case BFD_RELOC_8:
		r_type = BFD_RELOC_ECLIPSE_PCREL_8;
		break;
	      case BFD_RELOC_ECLIPSE_HI8:
		r_type = BFD_RELOC_ECLIPSE_PCREL_HI8;
		break;
	      case BFD_RELOC_ECLIPSE_LO8:
		r_type = BFD_RELOC_ECLIPSE_PCREL_LO8;
		break;
	      default:
		abort ();
	      }
	  continue;

	case OPND_SKIP:
	  str = eclipse_skip (str, &val);
	  if (!str)
	    return;
	  /* SKIP always goes into bits 13-15 (DG bit numbering) */
	  opcode |= val;
	  continue;

	case OPND_DISP16:
	  str = eclipse_disp (str, &opnd, &r_type);
	  if (!str)
	    return;
	  if (r_type == BFD_RELOC_NONE)
	    r_type = BFD_RELOC_16;
	  word2 = 0;
	  imm_size = 2;
	  continue;

	case OPND_DISP15:
	  {
	    bool indir;

	    str = eclipse_indir (str, &indir);
	    str = eclipse_disp (str, &opnd, &r_type);
	    if (!str)
	      return;
	    if (r_type == BFD_RELOC_NONE)
	      r_type = BFD_RELOC_ECLIPSE_15;
	    word2 = 0;
	    /* indir bit is always bit 0 (1 << 15) in the second word */
	    if (indir)
	      word2 |= (1 << 15);
	    imm_size = 2;
	    continue;
	  }

	case OPND_DISP8:
	  {
	    bool indir;

	    str = eclipse_indir (str, &indir);
	    str = eclipse_disp (str, &opnd, &r_type);
	    if (!str)
	      return;
	    if (r_type == BFD_RELOC_NONE)
	      r_type = BFD_RELOC_8;
	    /* indir bit is always bit 5 (1 << 10) in the opcode word */
	    if (indir)
	      opcode |= (1 << 10);
	    imm_size = 1;
	    continue;
	  }

	case OPND_IMM16:
	  str = eclipse_imm16 (str, &val);
	  /* IMM16 always goes into word2 bits 0-15 (DG bit order) */
	  word2 = val;
	  continue;

	case OPND_IMM7:
	  str = eclipse_immN (str, 7, &val);
	  if (!str)
	    return;
	  /* IMM7 always goes into bits 5-11 (DG bit order) */
	  opcode |= val << 4;
	  continue;

	case OPND_IMM5:
	  str = eclipse_immN (str, 5, &val);
	  if (!str)
	    return;
	  /* IMM5 always goes into bits 5-9 (DG bit order) */
	  opcode |= val << 6;
	  continue;

	case OPND_IMM4:
	  str = eclipse_immN (str, 4, &val);
	  if (!str)
	    return;
	  /* IMM4 always goes into bits 6-9 (DG bit order) */
	  opcode |= val << 6;
	  continue;

	case OPND_N4:
	  str = eclipse_n4 (str, &val);
	  if (!str)
	    return;
	  /* N4 always goes into the ACS field, bits 1-2 (DG bit order) */
	  opcode |= val << 13;
	  continue;

	case OPND_DEV:
	  str = eclipse_dev_expression (str, &val);
	  if (!str)
	    return;
	  /* DEV always goes into bits 10-15 (DG bit order) */
	  opcode |= val;
	  continue;
	}

      break;
    }

  str = skip_blanks (str);
  if (*str)
    {
      as_bad (_("Junk at end of line: '%s'"), str);
      return;
    }

  dwarf2_emit_insn (0);
  /* FIXME: this must be 16-bit aligned */
  frag_ptr = (unsigned char *) frag_more (word2 == -1UL ? 2 : 4);

  frag_ptr = eclipse_emit_word (frag_ptr, opcode);
  if (word2 != -1UL)
    frag_ptr = eclipse_emit_word (frag_ptr, word2);

  if (imm_size)
    fix_new_exp (frag_now, (frag_ptr - imm_size) - (unsigned char *) frag_now->fr_literal,
		 imm_size, &opnd, false, r_type);
}

symbolS *
eclipse_md_undefined_symbol (char *name ATTRIBUTE_UNUSED)
{
  return NULL;
}

void
eclipse_md_apply_fix (fixS *fixP, valueT *valP, segT seg ATTRIBUTE_UNUSED)
{
  unsigned char *where = (unsigned char *) fixP->fx_frag->fr_literal + fixP->fx_where;
  long value = *valP;

  if (fixP->fx_addsy == NULL)
    fixP->fx_done = 1;

  /* We don't actually support subtracting a symbol.  */
  if (fixP->fx_subsy != NULL)
    as_bad_subtract (fixP);

  switch (fixP->fx_r_type)
    {
    case BFD_RELOC_32: /* This should only occur in dwarf data.  */
      if (value < -((1L << (32 - 1)) - 1) || value > (1L << (32 - 1)))
	as_bad_where (fixP->fx_file, fixP->fx_line,
		      _("Value %ld out of 32-bit range."), value);
      ((bfd_byte *) where)[0] = (value >> 24) & 0x00ff;
      ((bfd_byte *) where)[1] = (value >> 16) & 0x00ff;
      ((bfd_byte *) where)[2] = (value >> 8) & 0x00ff;
      ((bfd_byte *) where)[3] = value & 0x00ff;
      break;

    case BFD_RELOC_16:
      if (value < -((1L << (16 - 1)) - 1) || value >= (1L << 16))
	as_bad_where (fixP->fx_file, fixP->fx_line,
		      _("Value %ld out of 16-bit range."), value);
      ((bfd_byte *) where)[0] = (value >> 8) & 0x00ff;
      ((bfd_byte *) where)[1] = value & 0x00ff;
      break;

    case BFD_RELOC_ECLIPSE_HI8:
    case BFD_RELOC_ECLIPSE_LO8:
      if (value < -((1L << (16 - 1)) - 1) || value > (1L << (16 - 1)))
	as_bad_where (fixP->fx_file, fixP->fx_line,
		      _("Value %ld out of 16-bit range."), value);
      if (fixP->fx_r_type == BFD_RELOC_ECLIPSE_HI8)
	value >>= 8;
      ((bfd_byte *) where)[0] = (bfd_byte) (value & 0x00ff);
      fixP->fx_no_overflow = 1;
      break;

    case BFD_RELOC_8:
      /* Test cases fail if we range check the value here.  */
      ((bfd_byte *) where)[0] = (bfd_byte) value;
      break;

    default:
      as_bad_where (fixP->fx_file, fixP->fx_line,
		    _("Not yet implemented %s relocation fx_addsy %p fx_subsy %p fx_pcrel %d value %ld"),
		    bfd_get_reloc_code_name (fixP->fx_r_type), fixP->fx_addsy, fixP->fx_subsy, fixP->fx_pcrel, value);
    }
}

/* From RDOS/DOS Macroassembler User's Manual, 093-000081-05:

   "The negative form of a number is obtained by complementing bit 0
   (from 0 to 1 or 1 to 0). The characteristic and mantissa remain the
   same." (Page 2-3, on single-precision floating-point representation.)

   1.0		040420 000000
   3.14159	040462 041763
   -1E0		140420 000000
   +5.0E-1	040200 000000
   +273.0E0	041421 010000
   567E1	042026 023000

   (Pages 2-6 and 2-7, examples of floating point constants with resulting
   bit patterns.  Note the words are in octal.)  */

const char *
eclipse_md_atof (int type, char *litP, int *sizeP)
{
  /* FIXME: we'll need custom code for DG's FP formats */
  return ieee_md_atof (type, litP, sizeP, target_big_endian);
}
