%ifndef _MEMSET_
%define _MEMSET_
; void* __cdecl memset(void* destination, int fill, size_t length)

%define destination dword [esp + 4]
%define fill dword [esp + 8]
%define length dword [esp + 12]

global memset
memset:
    mov ecx, length
    mov edx, destination
    mov eax, fill ; 仅使用低 8 位
memset.fill:
    mov byte [edx + ecx - 1], al
    loop memset.fill
    mov eax, edx
    mov esp, ebp
%undef destination
%undef fill
%undef length
%endif