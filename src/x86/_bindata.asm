GLOBAL _IncludedBinaryData
GLOBAL _IncludedBinaryDataSize

SECTION .data ALIGN = 4
_IncludedBinaryData: incbin "x86/bindata.rar"
datasize equ $-_IncludedBinaryData
_IncludedBinaryDataSize: dd datasize
