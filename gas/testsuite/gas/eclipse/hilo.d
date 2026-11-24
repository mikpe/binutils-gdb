#objdump: -dr

.*\.o:     file format elf32-eclipse


Disassembly of section .text:

00000000 <foo-0x4>:
   0:	f8 00       	ldi	0
			1: R_ECLIPSE_HI8	.text\+0x5
   2:	f8 05       	ldi	0x5
			3: R_ECLIPSE_LO8	.text\+0x5
