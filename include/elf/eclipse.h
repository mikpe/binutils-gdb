/* DG Eclipse/Nova ELF support for BFD.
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

#ifndef _ELF_ECLIPSE_H
#define _ELF_ECLIPSE_H

#include "elf/reloc-macros.h"

/* Processor specific flags for the ELF header e_flags field.  */
#define EF_ECLIPSE_MACH_ECLIPSE		0x01
#define EF_ECLIPSE_MACH_NOVA		0x02
#define EF_ECLIPSE_MACH_NOVA3		0x03
#define EF_ECLIPSE_MACH_NOVA4		0x04
#define EF_ECLIPSE_MACH_uNOVA		0x05
#define EF_ECLIPSE_MACH_MASK		0x0F

/* Relocations.  */
START_RELOC_NUMBERS (elf_eclipse_reloc_type)
  RELOC_NUMBER (R_ECLIPSE_NONE, 0)
  RELOC_NUMBER (R_ECLIPSE_GNU_VTINHERIT, 1)
  RELOC_NUMBER (R_ECLIPSE_GNU_VTENTRY, 2)
  RELOC_NUMBER (R_ECLIPSE_8, 3)
  RELOC_NUMBER (R_ECLIPSE_HI8, 4)
  RELOC_NUMBER (R_ECLIPSE_LO8, 5)
  RELOC_NUMBER (R_ECLIPSE_15, 6)
  RELOC_NUMBER (R_ECLIPSE_16, 7)
  RELOC_NUMBER (R_ECLIPSE_32, 8)
  RELOC_NUMBER (R_ECLIPSE_PCREL_8, 9)
  RELOC_NUMBER (R_ECLIPSE_PCREL_HI8, 10)
  RELOC_NUMBER (R_ECLIPSE_PCREL_LO8, 11)
  RELOC_NUMBER (R_ECLIPSE_PCREL_15, 12)
  RELOC_NUMBER (R_ECLIPSE_PCREL_16, 13)
END_RELOC_NUMBERS (R_ECLIPSE_max)

#endif /* _ELF_ECLIPSE_H */
