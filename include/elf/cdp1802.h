/* RCA CDP1802 ELF support for BFD.
   Copyright (C) 2024-2026 Free Software Foundation, Inc.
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

#ifndef _ELF_CDP1802_H
#define _ELF_CDP1802_H

#include "elf/reloc-macros.h"

/* Processor specific flags for the ELF header e_flags field.  */
#define EF_CDP1802_MACH_1802	0x01
#define EF_CDP1802_MACH_1804	0x02
#define EF_CDP1802_MACH_1804AC	0x03
#define EF_CDP1802_MACH_MASK	0x0F

/* Relocations.  */
START_RELOC_NUMBERS (elf_cdp1802_reloc_type)
  RELOC_NUMBER (R_CDP1802_NONE, 0)
  RELOC_NUMBER (R_CDP1802_8, 1)
  RELOC_NUMBER (R_CDP1802_HI8, 2)
  RELOC_NUMBER (R_CDP1802_LO8, 3)
  RELOC_NUMBER (R_CDP1802_16, 4)
  RELOC_NUMBER (R_CDP1802_32, 5)
  RELOC_NUMBER (R_CDP1802_GNU_VTINHERIT, 6)
  RELOC_NUMBER (R_CDP1802_GNU_VTENTRY, 7)
END_RELOC_NUMBERS (R_CDP1802_max)

#endif /* _ELF_CDP1802_H */
