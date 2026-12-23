#pragma once
#include "head/intr/gn_fileIOWindows.h"
#if GHDV_OPERATING_SYSTEM == GHDV_OPERATING_SYSTEM_WINDOWS

uint64_t ghdv_utf32PathToOperatingSystemPath(struct ghdv_FileIO* fileIO) {
	uint64_t returnValue = GHDV_RETURN_UNDEFINED;
	for (uint64_t utf32Index = GHDV_UINT64_0, utf16Index = GHDV_UINT64_0; returnValue == GHDV_RETURN_UNDEFINED; ++utf32Index) {
		if (fileIO->pathsUTF32[utf32Index] == 0b00000000'00000000'00000000'00000000) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
			returnValue = GHDV_RETURN_SUCCESS;
		if (fileIO->pathsUTF32[utf32Index] <= 0b00000000'00000000'11111111'11111111) //if the current utf32 character is within the range of the lower 16 bits, just copy it
			fileIO->pathsOperatingSystem[utf16Index++] = (uint16_t)fileIO->pathsUTF32[utf32Index];
		else { //if the current utf32 character requires 32 bits to represent
			fileIO->pathsUTF32[utf32Index] -= 0b00000000'00000001'00000000'00000000;
			fileIO->pathsOperatingSystem[utf16Index++] = (uint16_t)((fileIO->pathsUTF32[utf32Index] >> 10) + 0b00000000'00000000'11011000'00000000);
			fileIO->pathsOperatingSystem[utf16Index++] = (uint16_t)((fileIO->pathsUTF32[utf32Index] & 0b00000000'00000000'00000011'11111111) + 0b00000000'00000000'11011100'00000000);
		}
		if ((utf32Index >= fileIO->pathLength) || (utf16Index > fileIO->pathLength)) //if the length of either string exceeds the path length return an error
			returnValue = GHDV_RETURN_FAILURE;
	}
	return returnValue;
}
#endif