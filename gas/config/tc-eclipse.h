/* tc-eclipse.h -- Assembler for the DG Eclipse/Nova processors.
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

#ifndef TC_ECLIPSE
#define TC_ECLIPSE 1

#include "write.h"

/* The target BFD format.  */
#define TARGET_FORMAT "elf32-eclipse"

/* The target BFD architecture.  */
#define TARGET_ARCH bfd_arch_eclipse

/* The target BFD machine number.  */
#define TARGET_MACH bfd_mach_eclipse

/* The Eclipse/Nova is big endian.  */
#define TARGET_BYTES_BIG_ENDIAN 1

extern const char eclipse_md_shortopts[];
extern const struct option eclipse_md_longopts[];
extern const size_t eclipse_md_longopts_size;
extern int eclipse_md_parse_option (int, const char *);
extern void eclipse_md_show_usage (FILE *);
#define md_shortopts eclipse_md_shortopts
#define md_longopts eclipse_md_longopts
#define md_longopts_size eclipse_md_longopts_size
#define md_parse_option eclipse_md_parse_option
#define md_show_usage eclipse_md_show_usage

extern void eclipse_md_begin (void);
#define md_begin eclipse_md_begin

extern void eclipse_elf_final_processing (void);
#define elf_tc_final_processing eclipse_elf_final_processing

extern void eclipse_md_assemble (char *);
#define md_assemble eclipse_md_assemble

extern const pseudo_typeS eclipse_md_pseudo_table[];
#define md_pseudo_table eclipse_md_pseudo_table

extern const char eclipse_comment_chars[];
extern const char eclipse_line_comment_chars[];
extern const char eclipse_line_separator_chars[];
#define comment_chars eclipse_comment_chars
#define line_comment_chars eclipse_line_comment_chars
#define line_separator_chars eclipse_line_separator_chars

extern const char eclipse_EXP_CHARS[];
extern const char eclipse_FLT_CHARS[];
#define EXP_CHARS eclipse_EXP_CHARS
#define FLT_CHARS eclipse_FLT_CHARS

extern symbolS *eclipse_md_undefined_symbol (char *);
#define md_undefined_symbol eclipse_md_undefined_symbol

extern void eclipse_md_operand (expressionS *);
#define md_operand eclipse_md_operand

extern int eclipse_tc_address_bytes (void);
#define TC_ADDRESS_BYTES eclipse_tc_address_bytes

#define md_number_to_chars number_to_chars_bigendian

extern const char *eclipse_md_atof (int, char *, int *);
#define md_atof eclipse_md_atof

/* We do not want broken .word processing.  */
#define WORKING_DOT_WORD

extern int eclipse_md_estimate_size_before_relax (fragS *, segT);
#define md_estimate_size_before_relax eclipse_md_estimate_size_before_relax

extern void eclipse_md_convert_frag (bfd *, segT, fragS *);
#define md_convert_frag eclipse_md_convert_frag

extern void eclipse_md_apply_fix (fixS *, valueT *, segT);
#define md_apply_fix eclipse_md_apply_fix

/* Values passed to md_apply_fix don't include the symbol value.  */
#define MD_APPLY_SYM_VALUE(FIX) 0

extern arelent *eclipse_tc_gen_reloc (asection *, fixS *);
#define tc_gen_reloc eclipse_tc_gen_reloc

/* Call md_pcrel_from_section(), not md_pcrel_from().  */
extern long eclipse_md_pcrel_from_section (struct fix *, segT);
#define md_pcrel_from_section eclipse_md_pcrel_from_section
#define MD_PCREL_FROM_SECTION(FIXP, SEC) md_pcrel_from_section (FIXP, SEC)

extern valueT eclipse_md_section_align (segT, valueT);
#define md_section_align eclipse_md_section_align

#define LISTING_HEADER "DG Eclipse/Nova GAS LISTING"

/* Our no-op instruction isn't spelled "nop".  */
#define md_single_noop_insn "mov 0,0"

/* The rest are not described in internals.texi.  */

/* Permit temporary numeric labels.  */
#define LOCAL_LABELS_FB 1

/* .-foo gets turned into PC relative relocs.  */
#define DIFF_EXPR_OK

/* Dwarf support.  */
#define DWARF2_CIE_DATA_ALIGNMENT	(-1)
#define DWARF2_DEFAULT_RETURN_COLUMN	6

#endif /* TC_ECLIPSE */
