; v8: Trying to beat 54 bytes
; Trick: Use CALL instruction to place string right after it, 
;        then add offset via arithmetic to avoid 5-byte mov imm32
;
; Key: "call $+N" pushes IP of next instruction.
; If string is AFTER code (at offset 46 in v7), and we use:
;   call $+N  (E8 disp32 = 5 bytes) then pop ebx (1 byte) = 6 bytes
; vs current mov ebx, imm32 = 5 bytes. WORSE.
;
; Different trick: can ecx be set to 0 using XOR already happening?
; Yes -- Linux guarantees ecx=edx=0. Already exploited.
;
; Trick: use cdq AFTER setting eax to set edx=0 (not needed, already 0)
;
; New idea: What if the string starts at offset 32 and e_entry is also 32 but
; we jump over the string using the string bytes themselves as valid code?
; "/bin/sh\0" = 2F 62 69 6E 2F 73 68 00
; As code:
;   2F       = DAS (1 byte) -- modifies AL -- probably fine
;   62 69 6E = BOUND EBP, [ECX+0x6E] -- will fault if [ECX+0x6E] isn't valid! BAD
;
; Trick: can we use the e_ident[7] byte as a 1-byte instruction?
; e_entry could be 0x10007, then code at [7] executes then falls through to [8]...
; [7] = EI_OSABI = whatever we put there (flexible)
; [8..11] = p_offset = must be 0 = 0x00 0x00 0x00 0x00
; As code: [7] = ?? (some 1-byte instruction) then [8..11] = ADD [EAX], AL (x4)
; These ADD [EAX],AL would crash (eax doesn't point to writable mem). Unless we jump.
;
; What if [7] = 0xEB (JMP): but JMP needs a 2nd byte for displacement.
; 0xEB needs to be at [7] and displacement at [8]. But [8] must be 0 for p_offset!
; JMP with displacement 0 = jmp to NEXT instruction = fall through (no-op jump).
; 0xEB 0x00 = JMP SHORT +0 = jumps to [9]... then [9..11] = 00 00 00 = ADD [EAX],AL x3 = crash.
; And [12] = p_vaddr[0] = 0x00 again. More ADD [EAX],AL. Crash.
;
; OK, what if we use "jmp to _start" where _start is MUCH LATER, skipping all the header?
; The jump at [7-8] = EB 24 (JMP +36) would land at offset 8+2+36=46 (our current string loc).
; Then _start is at 46, code is there. But now we have NO jmp over the string (no jmp at 32)!
; Layout:
; [7]   EB              -- EI_OSABI = EB (start of jmp)
; [8]   24              -- p_offset[0] = 0x24 = 36 (displacement for jmp) 
;                          p_offset = 0x00000024 = 36 (non-zero but very small)
;                          This means the PT_LOAD segment starts at FILE OFFSET 36?? 
;                          If p_offset=36, then only bytes [36..] are mapped to memory at p_vaddr!
;                          This breaks the loading entirely! BAD.
;
; Can we use p_offset != 0? If p_offset=36, the kernel maps file starting at byte 36
; to VA p_vaddr=0x10000. Our e_entry would need to be in [p_vaddr, p_vaddr+p_filesz-p_offset].
; This gets very complicated.
; 
; CONCLUSION: 54 bytes is the PRACTICAL minimum for 32-bit tiny ELF.
;
; Final check: can we save 2 bytes by putting code AT [36-41] and using p_paddr trick?
; [36-41] = 6 bytes: enough for?
;   push 0xb  (2)
;   pop eax   (1)
;   int 0x80  (2)
; = 5 bytes... but no ebx setup! We needed 5 bytes for mov ebx,imm32.
;
; INTERESTING NEW IDEA: What if the STRING is put AT p_paddr fields [16..24]?
; No: [16-17]=e_type=2, [18-19]=e_machine=3 (MUST). [20-23]=p_filesz (used by kernel).
;
; Last idea: use 'xchg eax, ebx' (1 byte: 93) if we can get the string addr into eax first:
; If we set eax = str_addr (5 bytes: B8 XX XX XX XX) (+eax=11 setup) = more bytes, not fewer.
;
; I am CONVINCED 54 is optimal. Let me write the final clean version.

; v8: SAME AS v7 but let's try using 'cdq' to ensure edx=0 and skip 1 byte:
; After execve with ecx!=0: cdq sign-extends eax to edx. But eax=11>0, so cdq=edx=0.
; BUT ECX must also be 0. The Linux kernel GUARANTEES ecx=edx=0 at process start.
; So cdq isn't needed. We already leverage this.
;
; What about: can we use 'int 0x80' error to reuse 'int' as a 2-byte instruction 
; and somehow call without the explicit 'int'?
; Linux has no SYSENTER support in such old format. INT 0x80 is the way.
;
; ABSOLUTE FINAL v8: v7 is optimal at 54 bytes.

BITS 32
org 0x00010000

; === ELF Header + overlapping Program Header ===
               ;  ELF Offset|  ELF Field     | Phdr Field |  Value
db 0x7F,"ELF"  ;    0-3     | e_ident[magic] | -          | MUST be 7F 45 4C 46
dd 1           ;    4-7     | e_ident[4-7]   | p_type     | p_type=PT_LOAD(1)
dd 0           ;    8-11    | e_ident[8-11]  | p_offset   | p_offset=0 (start of file)
dd $$          ;   12-15    | e_ident[12-15] | p_vaddr    | p_vaddr=0x10000 (load base)
dw 2           ;   16-17    | e_type=2       | p_paddr low| ET_EXEC
dw 3           ;   18-19    | e_machine=3    | p_paddr hi | EM_386
dd _start      ;   20-23    | e_version      | p_filesz   | p_filesz>filesize (ok)
dd _start      ;   24-27    | e_entry=_start | p_memsz    | entry point + memsz
dd 4           ;   28-31    | e_phoff=4      | p_flags    | phdr at offset 4, flags=R

; === Code starts at offset 32 ===
; (Also: e_shoff[0..1]=first 2 code bytes, e_flags=next 4 bytes; all ignored)
_start:        ;  VA = 0x10020
push byte  0xb ; 32-33: 6A 0B  eax = sys_execve = 11
pop   eax      ; 34:    58
mov   ebx, str ; 35-39: BB 2E 00 01 00  ebx = VA of string = 0x10000+46=0x1002E
               ;        (ecx = edx = 0 guaranteed by Linux at process entry)
int   0x80     ; 40-41: CD 80  syscall: execve("/bin/sh", NULL, NULL)
               ;        On success: process is replaced. These bytes never run again:

; === Mandatory ELF fields (never executed on successful execve) ===
dw 0x20        ; 42-43: e_phentsize = 32 (sizeof Elf32_Phdr) -- KERNEL VALIDATES!
dw 1           ; 44-45: e_phnum = 1 -- KERNEL VALIDATES!

; === String at offset 46 ===
str:           ;  VA = 0x1002E
db "/bin/sh",0 ; 46-53: 8 bytes

filesize equ $ - $$ ; = 54 bytes
