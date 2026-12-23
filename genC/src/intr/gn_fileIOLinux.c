#pragma once
#include "head/intr/gn_fileIOLinux.h"
#if GHDV_OPERATING_SYSTEM == GHDV_OPERATING_SYSTEM_LINUX

uint64_t ghdv_utf32PathToOperatingSystemPath(struct ghdv_FileIO* fileIO) {
	uint64_t returnValue = GHDV_RETURN_UNDEFINED;
	for (uint64_t utf32Index = GHDV_UINT64_0, utf8Index = GHDV_UINT64_0; returnValue == GHDV_RETURN_UNDEFINED; ++utf32Index) {
		if (fileIO->pathsUTF32[utf32Index] == 0b00000000'00000000'00000000'00000000) //if the current utf32 character is the null byte, tell the loop to stop after writing it to the utf16 string
			returnValue = GHDV_RETURN_SUCCESS;
		if (fileIO->pathsUTF32[utf32Index] <= 0b00000000'00000000'00000000'01111111) //if the current utf32 character is within the range of a 1 byte utf8 character, just copy it
			utf8[utf8Index++] = (uint8_t)utf32[utf32Index];
		else if (fileIO->pathsUTF32[utf32Index] <= 0b00000000'00000000'00000111'11111111) { //if the current utf32 character is within the range of a 2 byte utf8 character
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'11000000 | (fileIO->pathsUTF32[utf32Index] >> 6));
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'10000000 | (fileIO->pathsUTF32[utf32Index] & 0b00000000'00000000'00000000'00111111));
		}
		else if (fileIO->pathsUTF32[utf32Index] <= 0b00000000'00000000'11111111'11111111) { //if the current utf32 character is within the range of a 3 byte utf8 character
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'11100000 | (fileIO->pathsUTF32[utf32Index] >> 12));
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'10000000 | ((fileIO->pathsUTF32[utf32Index] >> 6) & 0b00000000'00000000'00000000'00111111));
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'10000000 | (fileIO->pathsUTF32[utf32Index] & 0b00000000'00000000'00000000'00111111));
		}
		else { //if the current utf32 character is within the range of a 4 byte utf8 character
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'11110000 | (fileIO->pathsUTF32[utf32Index] >> 12));
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'10000000 | ((fileIO->pathsUTF32[utf32Index] >> 12) & 0b00000000'00000000'00000000'00111111));
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'10000000 | ((fileIO->pathsUTF32[utf32Index] >> 6) & 0b00000000'00000000'00000000'00111111));
			utf8[utf8Index++] = (uint8_t)(0b00000000'00000000'00000000'10000000 | (fileIO->pathsUTF32[utf32Index] & 0b00000000'00000000'00000000'00111111));
		}
		if ((utf32Index >= fileIO->pathLength) || (utf8Index > fileIO->pathLength)) //if the length of either string exceeds 4096 return an error
			returnValue = GHDV_RETURN_FAILURE;
	}
	return returnValue;
}
#endif