#pragma once

#include <string>
#include <vector>

void InitializeGame();

void HookGetSpeedVFuncs();

void LateInitPatches();

void FatalErrorExit();

void WriteFloat(float* targetAddr, float value, int32_t count = 1);

float* GetFloatAddressRipFromAddress(uint8_t* address, int32_t offset1, int32_t offset2);

float* GetFloatAddressRipFromPattern(const std::string& patternStr, int32_t offset1, int32_t offset2);

float* GetFloatAddressRipFromPattern(const std::string& patternStr, uint8_t* startAddress, int32_t offset1, int32_t offset2);

float* GetFloatAddressRipFromPattern(const std::string& patternStr, uint8_t* startAddress);

float* GetFloatAddressRipFromPattern(const std::string& patternStr);