#objdump: -drp

.*\.o:     file format elf32-cdp1802
private flags = 1: CDP1802 architecture


Disassembly of section .text:

00000000 <foo-0x4>:
   0:	f8 00       	ldi	0
			1: R_CDP1802_HI8	.text\+0x5
   2:	f8 05       	ldi	0x5
			3: R_CDP1802_LO8	.text\+0x5
