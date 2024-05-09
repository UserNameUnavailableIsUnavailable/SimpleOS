ASM_UNITS :=
C_UNITS := VideoTextModeClearLine VideoTextModeClearScreen VideoTextModeCopyLine \
	VideoTextModeGetColor VideoTextModeSetColor \
	VideoTextModeLocateCursor VideoTextModeLocateStart VideoTextModePositionCursor \
	VideoTextModePositionStart VideoTextModePrintFormatted VideoTextModePutChar  VideoTextModePutString

include $(SOURCE)/include/MakeSubmodule.in.mk