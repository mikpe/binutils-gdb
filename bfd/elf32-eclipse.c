/* ELF support for the DG Eclipse/Nova processors.
   Copyright (C) 2026 Free Software Foundation, Inc.
   Contributed by Mikael Pettersson <mikpelinux@gmail.com>

   This file is part of BFD, the Binary File Descriptor library.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; see the file COPYING3.  If not,
   see <http://www.gnu.org/licenses/>.  */

#include "sysdep.h"
#include "bfd.h"
#include "libbfd.h"
#include "elf-bfd.h"
#include "elf/eclipse.h"
#include "elf32-eclipse.h"
#include "libiberty.h"

/* The relocation "howto" table.  The elements must have the same
   indices as their R_ECLIPSE_ numbers in include/elf/eclipse.h.  */
static reloc_howto_type eclipse_elf_howto_table[] =
{
  /* No relocation.  */
  HOWTO (R_ECLIPSE_NONE,	/* type */
	 0,			/* rightshift */
	 0,			/* size (0 = byte, 1 = 2 byte, 2 = 4 byte) */
	 0,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_dont,/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_NONE",	/* name */
	 false,			/* partial_inplace */
	 0,			/* src_mask */
	 0,			/* dst_mask */
	 false),		/* pcrel_offset */

  /* GNU extension to record C++ vtable hierarchy.  */
  HOWTO (R_ECLIPSE_GNU_VTINHERIT,	/* type */
	 0,			/* rightshift */
	 4,			/* size */
	 0,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_dont,/* complain_on_overflow */
	 NULL,			/* special_function */
	 "R_ECLIPSE_GNU_VTINHERIT",	/* name */
	 false,			/* partial_inplace */
	 0,			/* src_mask */
	 0,			/* dst_mask */
	 false),		/* pcrel_offset */

  /* GNU extension to record C++ vtable member usage.  */
  HOWTO (R_ECLIPSE_GNU_VTENTRY,	/* type */
	 0,			/* rightshift */
	 4,			/* size */
	 0,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_dont,/* complain_on_overflow */
	 _bfd_elf_rel_vtable_reloc_fn,  /* special_function */
	 "R_ECLIPSE_GNU_VTENTRY",	/* name */
	 false,			/* partial_inplace */
	 0,			/* src_mask */
	 0,			/* dst_mask */
	 false),		/* pcrel_offset */

  /* An 8 bit absolute relocation.  */
  HOWTO (R_ECLIPSE_8,		/* type */
	 1,			/* rightshift */
	 1,			/* size */
	 8,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_8",		/* name */
	 false,			/* partial_inplace */
	 0x00,			/* src_mask */
	 0xff,			/* dst_mask */
	 false),		/* pcrel_offset */

  /* An 8 bit absolute relocation (upper byte).  */
  HOWTO (R_ECLIPSE_HI8,		/* type */
	 9,			/* rightshift */
	 1,			/* size */
	 8,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_HI8",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0x00ff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* An 8 bit absolute relocation (lower byte).  */
  HOWTO (R_ECLIPSE_LO8,		/* type */
	 1,			/* rightshift */
	 1,			/* size */
	 8,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_dont,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_LO8",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0x00ff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* A 15 bit absolute relocation.  */
  HOWTO (R_ECLIPSE_15,		/* type */
	 1,			/* rightshift */
	 2,			/* size */
	 16,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_15",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0x7fff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* A 16 bit absolute relocation.  */
  HOWTO (R_ECLIPSE_16,		/* type */
	 0,			/* rightshift */
	 2,			/* size */
	 16,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_16",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0xffff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* A 32 bit absolute relocation.  */
  HOWTO (R_ECLIPSE_32,		/* type */
	 0,			/* rightshift */
	 4,			/* size */
	 32,			/* bitsize */
	 false,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_32",	/* name */
	 false,			/* partial_inplace */
	 0x00000000,		/* src_mask */
	 0xffffffff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* An 8 bit PC-relative relocation.  */
  HOWTO (R_ECLIPSE_PCREL_8,	/* type */
	 1,			/* rightshift */
	 1,			/* size */
	 8,			/* bitsize */
	 true,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_PCREL_8",	/* name */
	 false,			/* partial_inplace */
	 0x00,			/* src_mask */
	 0xff,			/* dst_mask */
	 false),		/* pcrel_offset */

  /* An 8 bit PC-relative relocation (upper byte).  */
  HOWTO (R_ECLIPSE_PCREL_HI8,	/* type */
	 9,			/* rightshift */
	 1,			/* size */
	 8,			/* bitsize */
	 true,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_PCREL_HI8",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0x00ff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* An 8 bit PC-relative relocation (lower byte).  */
  HOWTO (R_ECLIPSE_PCREL_LO8,	/* type */
	 1,			/* rightshift */
	 1,			/* size */
	 8,			/* bitsize */
	 true,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_dont,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_PCREL_LO8",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0x00ff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* A 15 bit PC-relative relocation.  */
  HOWTO (R_ECLIPSE_PCREL_15,	/* type */
	 1,			/* rightshift */
	 2,			/* size */
	 16,			/* bitsize */
	 true,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_PCREL_15",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0x7fff,		/* dst_mask */
	 false),		/* pcrel_offset */

  /* A 16 bit PC-relative relocation.  */
  HOWTO (R_ECLIPSE_PCREL_16,	/* type */
	 0,			/* rightshift */
	 2,			/* size */
	 16,			/* bitsize */
	 true,			/* pc_relative */
	 0,			/* bitpos */
	 complain_overflow_bitfield,	/* complain_on_overflow */
	 bfd_elf_generic_reloc,	/* special_function */
	 "R_ECLIPSE_PCREL_16",	/* name */
	 false,			/* partial_inplace */
	 0x0000,		/* src_mask */
	 0xffff,		/* dst_mask */
	 false),		/* pcrel_offset */
};

static reloc_howto_type *
eclipse_reloc_type_lookup (bfd *abfd ATTRIBUTE_UNUSED, bfd_reloc_code_real_type code)
{
  enum elf_eclipse_reloc_type r = R_ECLIPSE_NONE;

  switch (code)
    {
    case BFD_RELOC_NONE:
      r = R_ECLIPSE_NONE;
      break;
    case BFD_RELOC_VTABLE_INHERIT:
      r = R_ECLIPSE_GNU_VTINHERIT;
      break;
    case BFD_RELOC_VTABLE_ENTRY:
      r = R_ECLIPSE_GNU_VTENTRY;
      break;
    case BFD_RELOC_8:
      r = R_ECLIPSE_8;
      break;
    case BFD_RELOC_ECLIPSE_HI8:
      r = R_ECLIPSE_HI8;
      break;
    case BFD_RELOC_ECLIPSE_LO8:
      r = R_ECLIPSE_LO8;
      break;
    case BFD_RELOC_ECLIPSE_15:
      r = R_ECLIPSE_15;
      break;
    case BFD_RELOC_16:
      r = R_ECLIPSE_16;
      break;
    case BFD_RELOC_32:
      r = R_ECLIPSE_32;
      break;
    case BFD_RELOC_ECLIPSE_PCREL_8:
      r = R_ECLIPSE_PCREL_8;
      break;
    case BFD_RELOC_ECLIPSE_PCREL_HI8:
      r = R_ECLIPSE_PCREL_HI8;
      break;
    case BFD_RELOC_ECLIPSE_PCREL_LO8:
      r = R_ECLIPSE_PCREL_LO8;
      break;
    case BFD_RELOC_ECLIPSE_PCREL_15:
      r = R_ECLIPSE_PCREL_15;
      break;
    case BFD_RELOC_ECLIPSE_PCREL_16:
      r = R_ECLIPSE_PCREL_16;
      break;
    default:
      return NULL;
    }

  return &eclipse_elf_howto_table[r];
}

static reloc_howto_type *
eclipse_reloc_name_lookup (bfd *abfd ATTRIBUTE_UNUSED, const char *r_name)
{
  unsigned int i;

  for (i = 0; i < ARRAY_SIZE (eclipse_elf_howto_table); i++)
    if (eclipse_elf_howto_table[i].name != NULL
	&& strcasecmp (eclipse_elf_howto_table[i].name, r_name) == 0)
      return &eclipse_elf_howto_table[i];

  return NULL;
}

static bool
eclipse_info_to_howto_rela (bfd *abfd, arelent *cache_ptr, Elf_Internal_Rela *dst)
{
  unsigned int r_type;

  r_type = ELF32_R_TYPE (dst->r_info);
  if (r_type >= (unsigned int) R_ECLIPSE_max)
    {
      /* xgettext:c-format */
      _bfd_error_handler (_("%pB: unsupported relocation type %#x"),
			  abfd, r_type);
      bfd_set_error (bfd_error_bad_value);
      return false;
    }
  cache_ptr->howto = &eclipse_elf_howto_table[r_type];
  return true;
}

/* Return the section that should be marked against GC for a given
   relocation.  */

static asection *
eclipse_gc_mark_hook (asection *sec,
		      struct bfd_link_info *info,
		      struct elf_reloc_cookie *cookie,
		      struct elf_link_hash_entry *h,
		      unsigned int symndx)
{
  if (h != NULL)
    switch (ELF32_R_TYPE (cookie->rel->r_info))
      {
      case R_ECLIPSE_GNU_VTINHERIT:
      case R_ECLIPSE_GNU_VTENTRY:
	return NULL;
      }

  return _bfd_elf_gc_mark_hook (sec, info, cookie, h, symndx);
}

/* Look through the relocs for a section during the first phase.
   Since we don't do .gots or .plts, we just need to consider the
   virtual table relocs for gc.  */

static bool
eclipse_check_relocs (bfd *abfd,
		      struct bfd_link_info *info,
		      asection *sec,
		      const Elf_Internal_Rela *relocs)
{
  Elf_Internal_Shdr *symtab_hdr;
  struct elf_link_hash_entry **sym_hashes;
  const Elf_Internal_Rela *rel;
  const Elf_Internal_Rela *rel_end;

  if (bfd_link_relocatable (info))
    return true;

  symtab_hdr = &elf_symtab_hdr (abfd);
  sym_hashes = elf_sym_hashes (abfd);
  rel_end = relocs + sec->reloc_count;

  for (rel = relocs; rel < rel_end; rel++)
    {
      struct elf_link_hash_entry *h;
      unsigned long r_symndx;

      r_symndx = ELF32_R_SYM (rel->r_info);

      if (r_symndx < symtab_hdr->sh_info)
	h = NULL;
      else
	{
	  h = sym_hashes[r_symndx - symtab_hdr->sh_info];
	  while (h->root.type == bfd_link_hash_indirect
		 || h->root.type == bfd_link_hash_warning)
	    h = (struct elf_link_hash_entry *) h->root.u.i.link;
	}

      switch (ELF32_R_TYPE (rel->r_info))
	{
	/* This relocation describes the C++ object vtable hierarchy.
	   Reconstruct it for later use during GC.  */
	case R_ECLIPSE_GNU_VTINHERIT:
	  if (!bfd_elf_gc_record_vtinherit (abfd, sec, h, rel->r_offset))
	    return false;
	  break;

	/* This relocation describes which C++ vtable entries are actually
	   used.  Record for later use during GC.  */
	case R_ECLIPSE_GNU_VTENTRY:
	  if (!bfd_elf_gc_record_vtentry (abfd, sec, h, rel->r_offset))
	    return false;
	  break;
	}
    }

  return true;
}

/* Relocate an Eclipse ELF section.  */

static int
eclipse_relocate_section (struct bfd_link_info *info,
			  bfd *input_bfd,
			  asection *input_section,
			  bfd_byte *contents,
			  Elf_Internal_Rela *relocs,
			  Elf_Internal_Sym *local_syms,
			  asection **local_sections)
{
  Elf_Internal_Shdr *symtab_hdr;
  struct elf_link_hash_entry **sym_hashes;
  Elf_Internal_Rela *rel, *relend;

  symtab_hdr = &elf_symtab_hdr (input_bfd);
  sym_hashes = elf_sym_hashes (input_bfd);
  relend = relocs + input_section->reloc_count;

  for (rel = relocs; rel < relend; rel++)
    {
      int r_type;
      reloc_howto_type *howto;
      unsigned long r_symndx;
      Elf_Internal_Sym *sym;
      asection *sec;
      struct elf_link_hash_entry *h;
      bfd_vma relocation;
      bfd_reloc_status_type r;

      r_symndx = ELF32_R_SYM (rel->r_info);
      r_type = ELF32_R_TYPE (rel->r_info);

      if (r_type == R_ECLIPSE_GNU_VTENTRY
	  || r_type == R_ECLIPSE_GNU_VTINHERIT)
	continue;

      howto = eclipse_elf_howto_table + r_type;
      h = NULL;
      sym = NULL;
      sec = NULL;

      if (r_symndx < symtab_hdr->sh_info)
	{
	  sym = local_syms + r_symndx;
	  sec = local_sections[r_symndx];
	  relocation = _bfd_elf_rela_local_sym (info->output_bfd, sym, &sec, rel);
	}
      else
	{
	  bool unresolved_reloc, warned, ignored;

	  RELOC_FOR_GLOBAL_SYMBOL (info, input_bfd, input_section, rel,
				   r_symndx, symtab_hdr, sym_hashes,
				   h, sec, relocation,
				   unresolved_reloc, warned, ignored);
	}

      if (sec != NULL && discarded_section (sec))
	RELOC_AGAINST_DISCARDED_SECTION (info, input_bfd, input_section,
					 rel, 1, relend, R_ECLIPSE_NONE,
					 howto, 0, contents);

      if (bfd_link_relocatable (info))
	{
#if 0 /* TODO: some targets do this, some do not. */
	  /* This is a relocatable link.  We don't have to change
	     anything, unless the reloc is against a section symbol,
	     in which case we have to adjust according to where the
	     section symbol winds up in the output section.  */
	  if (sym != NULL && ELF_ST_TYPE (sym->st_info) == STT_SECTION)
	    rel->r_addend += sec->output_offset;
#endif
	  continue;
	}

      r = _bfd_final_link_relocate (howto, input_bfd, input_section,
				    contents, rel->r_offset,
				    relocation, rel->r_addend);

      if (r != bfd_reloc_ok)
	{
	  const char *name;
	  const char *msg = (const char *) 0;

	  if (h != NULL)
	    name = h->root.root.string;
	  else
	    {
	      name = bfd_elf_string_from_elf_section
		      (input_bfd, symtab_hdr->sh_link, sym->st_name);
	      if (name == NULL || *name == '\0')
		name = bfd_section_name (sec);
	    }

	  switch (r)
	    {
	    case bfd_reloc_overflow:
	      (*info->callbacks->reloc_overflow)
		(info, (h ? &h->root : NULL), name, howto->name,
		 (bfd_vma) 0, input_bfd, input_section, rel->r_offset);
	      break;

	    case bfd_reloc_undefined:
	      (*info->callbacks->undefined_symbol)
		(info, name, input_bfd, input_section, rel->r_offset, true);
	      break;

	    case bfd_reloc_outofrange:
	      msg = _("internal error: out of range error");
	      break;

	    case bfd_reloc_notsupported:
	      msg = _("internal error: unsupported relocation error");
	      break;

	    case bfd_reloc_dangerous:
	      msg = _("internal error: dangerous error");
	      break;

	    default:
	      msg = _("internal error: unknown error");
	      break;
	    }

	  if (msg)
	    (*info->callbacks->warning) (info, msg, name, input_bfd,
					 input_section, rel->r_offset);
	}
    }

  return true;
}

static unsigned long
eclipse_mach_from_flags (flagword flags)
{
  switch (flags & EF_ECLIPSE_MACH_MASK)
    {
    case EF_ECLIPSE_MACH_ECLIPSE:
      return bfd_mach_eclipse;
    case EF_ECLIPSE_MACH_NOVA:
      return bfd_mach_nova;
    case EF_ECLIPSE_MACH_NOVA3:
      return bfd_mach_nova3;
    case EF_ECLIPSE_MACH_NOVA4:
      return bfd_mach_nova4;
    case EF_ECLIPSE_MACH_uNOVA:
      return bfd_mach_unova;
    default:
      return 0;		/* note: all bfd_mach_{eclipse,*nova*} are != 0 */
    }
}

flagword
eclipse_flags_from_mach (unsigned long mach)
{
  switch (mach)
    {
    default:
    case bfd_mach_eclipse:
      return EF_ECLIPSE_MACH_ECLIPSE;
    case bfd_mach_nova:
      return EF_ECLIPSE_MACH_NOVA;
    case bfd_mach_nova3:
      return EF_ECLIPSE_MACH_NOVA3;
    case bfd_mach_nova4:
      return EF_ECLIPSE_MACH_NOVA4;
    case bfd_mach_unova:
      return EF_ECLIPSE_MACH_uNOVA;
    }
}

static bool
eclipse_object_p (bfd *abfd)
{
  unsigned long mach;

  mach = eclipse_mach_from_flags (elf_elfheader (abfd)->e_flags);
  if (!mach)
    return false;

  return bfd_default_set_arch_mach (abfd, bfd_arch_eclipse, mach);
}

static bool
eclipse_merge_private_bfd_data (bfd *ibfd, struct bfd_link_info *info)
{
  bfd *obfd = info->output_bfd;
  flagword in_flags, out_flags;
  unsigned long in_mach, out_mach;

  if (bfd_get_flavour (ibfd) != bfd_target_elf_flavour
      || bfd_get_flavour (obfd) != bfd_target_elf_flavour)
    return true;

  in_flags = elf_elfheader (ibfd)->e_flags;
  in_mach = eclipse_mach_from_flags (in_flags);
  if (!in_mach)
    {
      _bfd_error_handler (_("%pB: unknown machine flags %#x"),
			  ibfd, in_flags & EF_ECLIPSE_MACH_MASK);
      bfd_set_error (bfd_error_bad_value);
      return false;
    }

  if (!elf_flags_init (obfd))
    {
      elf_flags_init (obfd) = true;
      elf_elfheader (obfd)->e_flags = in_flags;
      bfd_default_set_arch_mach (obfd, bfd_arch_eclipse, in_mach);
      return true;
    }

  out_flags = elf_elfheader (obfd)->e_flags;
  out_mach = eclipse_mach_from_flags (out_flags);
  if (!out_mach)
    return false;

  if (in_mach > out_mach)
    {
      out_flags &= ~EF_ECLIPSE_MACH_MASK;
      out_flags |= in_flags & EF_ECLIPSE_MACH_MASK;
      elf_elfheader (obfd)->e_flags = out_flags;
      bfd_default_set_arch_mach (obfd, bfd_arch_eclipse, in_mach);
    }

  return true;
}

static bool
eclipse_print_private_bfd_data (bfd *abfd, void *ptr)
{
  FILE *file = (FILE *) ptr;

  BFD_ASSERT (abfd != NULL && ptr != NULL);

  _bfd_elf_print_private_bfd_data (abfd, ptr);

  /* xgettext:c-format.  */
  fprintf (file, _("private flags = %lx: "), elf_elfheader (abfd)->e_flags);

  switch (elf_elfheader (abfd)->e_flags & EF_ECLIPSE_MACH_MASK)
    {
    default:
    case EF_ECLIPSE_MACH_ECLIPSE:
      fprintf (file, _("Eclipse architecture"));
      break;
    case EF_ECLIPSE_MACH_NOVA:
      fprintf (file, _("Nova architecture"));
      break;
    case EF_ECLIPSE_MACH_NOVA3:
      fprintf (file, _("Nova 3 architecture"));
      break;
    case EF_ECLIPSE_MACH_NOVA4:
      fprintf (file, _("Nova 4 architecture"));
      break;
    case EF_ECLIPSE_MACH_uNOVA:
      fprintf (file, _("microNOVA architecture"));
      break;
    }

  fputc ('\n', file);

  return true;
}

#define ELF_ARCH				bfd_arch_eclipse
#define ELF_MACHINE_CODE			EM_ECLIPSE
#define ELF_MAXPAGESIZE				256

#define TARGET_BIG_NAME				"elf32-eclipse"
#define TARGET_BIG_SYM				eclipse_elf32_vec

#define elf_backend_can_gc_sections		1
#define elf_backend_check_relocs		eclipse_check_relocs
#define elf_backend_gc_mark_hook		eclipse_gc_mark_hook
#define elf_backend_object_p			eclipse_object_p
#define elf_backend_rela_normal			1
#define elf_backend_relocate_section		eclipse_relocate_section

#define elf_info_to_howto			eclipse_info_to_howto_rela

#define bfd_elf32_bfd_reloc_type_lookup		eclipse_reloc_type_lookup
#define bfd_elf32_bfd_reloc_name_lookup		eclipse_reloc_name_lookup
#define bfd_elf32_bfd_merge_private_bfd_data	eclipse_merge_private_bfd_data
#define bfd_elf32_bfd_print_private_bfd_data	eclipse_print_private_bfd_data

#include "elf32-target.h"
