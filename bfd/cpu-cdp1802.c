/* BFD support for the RCA CDP1802 processor.
   Copyright (C) 2024-2026 Free Software Foundation, Inc.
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
bfd_cdp1802_compatible (const bfd_arch_info_type *a, const bfd_arch_info_type *b)
{
  /* This is where a target would inspect the sub-model (mach) of the two
     bfds and determine what their combination resolves to.  For CDP1802
     the default works as-is.  */
  return bfd_default_compatible (a, b);
}

#define N(MACHINE, PRINT, DEFAULT, NEXT)					\
  {										\
    16,				/* Bits in a word.  */				\
    16,				/* Bits in an address.  */			\
    8,				/* Bits in a byte.  */				\
    bfd_arch_cdp1802,		/* Architecture.  */				\
    MACHINE,			/* Machine.  */					\
    "cdp1802",			/* Architecture name.  */			\
    PRINT,			/* Printable name.  */				\
    1,				/* Section align power.  */			\
    DEFAULT,			/* Is this the default?  */			\
    bfd_cdp1802_compatible,	/* Architecture comparison function.  */	\
    bfd_default_scan,		/* String to architecture conversion.  */	\
    bfd_arch_default_fill,	/* Default fill.  */				\
    NEXT,			/* Next in list.  */				\
    0 /* Maximum offset of a reloc from the start of an insn.  */		\
  }

#define NN(I) (&bfd_cdp1802_mach[I])

static const bfd_arch_info_type bfd_cdp1802_mach[] =
{
  N (bfd_mach_cdp1802,   "cdp1802",   false, NN (1)),
  N (bfd_mach_cdp1804,   "cdp1804",   false, NN (2)),
  N (bfd_mach_cdp1804ac, "cdp1804ac", false, NULL),
};

const bfd_arch_info_type bfd_cdp1802_arch =
  N (0, "cdp1802", true, NN (0));
