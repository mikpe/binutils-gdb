/* BFD support for the DG Eclipse/Nova processors.
   Copyright (C) 2026 Free Software Foundation, Inc.
   Contributed by Mikael Pettersson <mikpelinux@gmail.com>.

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

static const bfd_arch_info_type *
bfd_eclipse_compatible (const bfd_arch_info_type *a, const bfd_arch_info_type *b)
{
  if (a->arch != b->arch)
    return NULL;

  if (a->mach == b->mach)
    return a;

  /* The Eclipse and the microNOVA are only compatible with themselves.  */
  if (a->mach == bfd_mach_eclipse
      || b->mach == bfd_mach_eclipse
      || a->mach == bfd_mach_unova
      || b->mach == bfd_mach_unova)
    return NULL;

  /* Two non-microNOVA Novas.  Pick the one with the larger machine number.  */
  return (a->mach > b->mach) ? a : b;
}

#define N(MACHINE, PRINT, DEFAULT, NEXT)					\
  {										\
    16,				/* Bits in a word.  */				\
    16,				/* Bits in an address.  */			\
    8,				/* Bits in a byte.  */				\
    bfd_arch_eclipse,		/* Architecture.  */				\
    MACHINE,			/* Machine.  */					\
    "eclipse",			/* Architecture name.  */			\
    PRINT,			/* Printable name.  */				\
    1,				/* Section align power.  */			\
    DEFAULT,			/* Is this the default?  */			\
    bfd_eclipse_compatible,	/* Architecture comparison function.  */	\
    bfd_default_scan,		/* String to architecture conversion.  */	\
    bfd_arch_default_fill,	/* Default fill.  */				\
    NEXT,			/* Next in list.  */				\
    0 /* Maximum offset of a reloc from the start of an insn.  */		\
  }

#define NN(I) (&bfd_eclipse_mach[I])

static const bfd_arch_info_type bfd_eclipse_mach[] =
{
  N (bfd_mach_nova,    "nova",      false, NN (1)),
  N (bfd_mach_nova3,   "nova3",     false, NN (2)),
  N (bfd_mach_nova4,   "nova4",     false, NN (3)),
  N (bfd_mach_unova,   "micronova", false, NULL),
};

const bfd_arch_info_type bfd_eclipse_arch =
  N (bfd_mach_eclipse, "eclipse",   true, NN (0));
