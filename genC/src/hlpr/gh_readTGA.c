#include "head/hlpr/gh_readTGA.h"

void ghdv_readTGA(uint8_t* GHDV_RESTRICT character, FILE** GHDV_RESTRICT readFile) {
	uint8_t idLength = UINT8_C(0);
	uint32_t input = UINT32_C(0);
	fread((void*)&idLength, sizeof(uint8_t), 1, *readFile);
	fseek(*readFile, 17 + idLength, SEEK_CUR);
	for (size_t currentCharacterIndex = UINTMAX_C(0); currentCharacterIndex < 15; ++currentCharacterIndex) {
		input = UINT32_C(0);
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_128;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_64;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_32;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_16;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_8;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_4;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_2;
		fread((void*)&input, sizeof(uint32_t), 1, *readFile);
		if (input != UINT32_C(0))
			character[currentCharacterIndex] += GHDV_UINT8_1;
	}
}