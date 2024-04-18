C_UNITS := QueryMemoryInfo CreatePrimitiveMemoryPool AllocateFrame AllocatePageForKernel FreeFrame FreePage HandlePageFault
ASM_UNITS := AquireAvailableBit ReleaseOccupiedBit

include $(SOURCE)/include/MakeSubmodule.in.mk