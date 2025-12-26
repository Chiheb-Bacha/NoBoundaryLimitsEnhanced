#include "pch.h"
#include <cstdint>
#include <string_view>
#include <cassert>
#include "Game.h"
#include <fstream>
#include "Logging.h"
#include "GameVersion.h"
#include <sstream>
#include "Globals.h"
#include "Pointers.h"

static constexpr float negativeBounds = -10000000.0f;
static constexpr float positiveBounds = -negativeBounds;

#pragma region VelocityLimitPatch
static constexpr float maxSpeed = 10000000.0f;
using OrigPtr = float(*)(void*);

static OrigPtr origBase;
static OrigPtr origPhys;
static OrigPtr origDamp;

// To get the Km/h value, multiply by approximately 3,59375 (e.g. 160.0f * 3,59375 = 575Km/h)
// g_entityMaxSpeed is normally 150.0f, and g_planeMaxSpeed is normally 160.0f, but I find those values using pattern scanning, just in case they change in the future.
template<OrigPtr* orig>
float GetMaxSpeed(void* self)
{
	auto val = (*orig)(self);

	if (val == g_entityMaxSpeed || val == g_planeMaxSpeed)
	{
		val = maxSpeed;
	}

	return val;
}

void HookGetSpeedVFuncs() {
	// The velocity limit patch is adapted from FiveM:
	// https://github.com/citizenfx/fivem/blob/1062db8a7b8e0c03f7c159be4cbfa181f49b2cc1/code/components/gta-streaming-five/src/PatchMaxSpeed.cpp
	void** vtblBase;
	void** vtblPhys;
	void** vtblDamp;

	size_t offset;
	constexpr FileVersion VERSION_1_2802_0{ 1, 0, 2802, 0 };

	if (g_isEnhanced) {
		auto address = MemScanner::FindPatternBmh("0f 85 ? ? ? ? 48 89 f1 e8 ? ? ? ? 48 8d 05");
		vtblBase = (void**)(*reinterpret_cast<int32_t*>(address + 17) + address + 21);

		address = MemScanner::FindPatternBmh("48 8d 05 ? ? ? ? eb 0e 48 c7 01 00 00 00 00", address);
		vtblPhys = (void**)(*reinterpret_cast<int32_t*>(address + 3) + address + 7);
		vtblDamp = (void**)(*reinterpret_cast<int32_t*>(address + 19) + address + 23);

		offset = 23;
	}
	else {
		auto address = MemScanner::FindPatternBmh("75 3A 48 8B D1 48 8B CB E8 ? ? ? ? 48 8D 05");

		auto funcAddr = (uint8_t*)(*reinterpret_cast<int32_t*>(address + 9) + address + 13);
		vtblBase = (void**)(*reinterpret_cast<int32_t*>(funcAddr + 17) + funcAddr + 21);
		vtblPhys = (void**)(*reinterpret_cast<int32_t*>(address + 16) + address + 20);
		vtblDamp = (void**)(*reinterpret_cast<int32_t*>(address + 36) + address + 40);

		offset = GetCurrentProcessVersionComparable() >= VERSION_1_2802_0.ToComparable() ? 23 : 17;
	}

	auto doPatch = [](void** funcPtr, auto tgtFunc, auto* saveFunc)
		{
			DWORD oldProtect;
			VirtualProtect(funcPtr, sizeof(*funcPtr), PAGE_EXECUTE_READWRITE, &oldProtect);
			*saveFunc = (decltype(*saveFunc))*funcPtr;
			*funcPtr = tgtFunc;
			VirtualProtect(funcPtr, sizeof(*funcPtr), oldProtect, &oldProtect);
		};

	doPatch(&vtblBase[offset], GetMaxSpeed<&origBase>, &origBase);
	doPatch(&vtblPhys[offset], GetMaxSpeed<&origPhys>, &origPhys);
	doPatch(&vtblDamp[offset], GetMaxSpeed<&origDamp>, &origDamp);
}
#pragma endregion


void InitializeGame()
{
	DWORD oldProtect;

#pragma region EXTEND_WORLD_BOUNDARY_FOR_PLAYER Patch
	// Here I patch EXTEND_WORLD_BOUNDARY_FOR_PLAYER so that the game doesn't overwrite our limits by calling this native.
	// This means EXTEND_WORLD_BOUNDARY_FOR_PLAYER does nothing after this patch.
	if (g_isEnhanced) {
		auto address = MemScanner::FindPatternBmh("0f 57 c0 66 0f 3a 0c 01 ? 0f 28 c8");
		VirtualProtect(address, 3, PAGE_EXECUTE_READWRITE, &oldProtect);
		memcpy(address, "\xC3\x90\x90", 3);
		VirtualProtect(address, 3, oldProtect, &oldProtect);
	}
	else {
		auto address = MemScanner::FindPatternBmh("0f 28 09 0f 28 c1 0f 5f 0d");
		VirtualProtect(address, 3, PAGE_EXECUTE_READWRITE, &oldProtect);
		memcpy(address, "\xC3\x90\x90", 3);
		VirtualProtect(address, 3, oldProtect, &oldProtect);
	}
#pragma endregion

#pragma region Entity Spawm Boundary Patch
	float* positiveSpawnCoord1;
	float* negativeSpawnCoord1;

	if (g_isEnhanced) {
		positiveSpawnCoord1 = GetFloatAddressRipFromPattern("3d ff ff 00 00 0f 84 ? ? ? ? 0f 28 0d", 29, 33);
		negativeSpawnCoord1 = GetFloatAddressRipFromPattern("f3 0f 10 1d ? ? ? ? 0f 5f d0 66 0f 3a 0c 25");
	}
	else {
		positiveSpawnCoord1 = GetFloatAddressRipFromPattern("f3 0f 10 0d ? ? ? ? 41 0f 28 c0 73 ? 0f 57 c1", 21, 25);
		negativeSpawnCoord1 = GetFloatAddressRipFromPattern("f3 0f 10 2d ? ? ? ? f3 0f 5c c8");
	}

	WriteFloat(positiveSpawnCoord1, positiveBounds);
	WriteFloat(negativeSpawnCoord1, negativeBounds);
#pragma endregion

#pragma region Explosion boundary patch
	if (g_isEnhanced) {
		float* explosionBoundaryAddr1 = GetFloatAddressRipFromPattern("0f 28 c8 66 0f 15 c8 f3 0f 58 0d ? ? ? ? 0f 57 d2", 11, 15);
		WriteFloat(explosionBoundaryAddr1, negativeBounds);
	}
	else {
		float* explosionBoundaryAddr1 = GetFloatAddressRipFromPattern("41 0f 28 c0 41 0f c6 c0 ? f3 0f 5c 05 ? ? ? ? 0f 2f c7", 13, 17);
		WriteFloat(explosionBoundaryAddr1, positiveBounds);		
	}
#pragma endregion

#pragma region Global Height Patch
	float* globalHeightAddr; // If you go over the limit, your aircraft won't be able to gain any altitude and will be forced to descend until you're belowe the limit
	float* entityHeightLimit; // This is for entities other than planes. If you try to set your Z coordinate over this limit using a trainer, you will be brought back below this limit.
	if (g_isEnhanced) {
		globalHeightAddr = GetFloatAddressRipFromPattern("f3 0f 10 0d ? ? ? ? 48 8b 46 ? 0f b7 40");
		entityHeightLimit = GetFloatAddressRipFromPattern("0f 13 1e f3 0f 10 05 ? ? ? ? f3 0f 5d c1 f3 0f 10 15", 7, 11);
	}
	else {
		globalHeightAddr = GetFloatAddressRipFromPattern("48 8b 43 ? 0f b7 40 ? 3b 05 ? ? ? ? 75 ? f3 0f 10 0d ? ? ? ? 0f 2f c1", -4, 0);
		entityHeightLimit = GetFloatAddressRipFromPattern("f3 0f 10 05 ? ? ? ? 0f 14 eb f3 0f 10 1d");
	}
	WriteFloat(globalHeightAddr, positiveBounds);
	WriteFloat(entityHeightLimit, positiveBounds);
#pragma endregion

#pragma region Submarine depth patch
	if (g_isEnhanced) {

		// This set the depth of the ocean, which is then used to calculate the distance to the bottom of the ocean on the HUD
		auto address = MemScanner::FindPatternBmh("f2 0f 11 84 24 ? ? ? ? c7 84 24 ? ? ? ? ? ? ? ? 48 8d b4 24");
		*(float*)(address + 16) = negativeBounds;

		// This value determines how deep a submarine can go. Below this value, you can't descend anymore, and even if you do, the game will start pushing you up until you reach this depth.
		// Your submarine would be launched in the air and kept "hovering" slightly below this value if you set it to a positive value.
		float* submarineMaxDepth = GetFloatAddressRipFromPattern("f3 0f 10 3d ? ? ? ? 0f 2e f8 77 ? f6 86"); 
		WriteFloat(submarineMaxDepth, negativeBounds);

		address = MemScanner::FindPatternBmh("c6 86 bc ? ? ? ? f2 0f 10 05 ? ? ? ? f2 0f 11 86 ? ? ? ? c7 86");
		// unconditional jmp so that the game always uses our values (0x1bd can be set by scripts using the native SET_SUBMARINE_CRUSH_DEPTHS to override the game's defaults)
		*(uint8_t*)(address - 29) = 0xEB; 
		// If set to 0, no damage is applied. This should be unnecessary, since we extend the limits at which the damage is applied, but why not.
		*(uint8_t*)(address + 6) = 0x00; 

		float* submarineCrushDepths = GetFloatAddressRipFromAddress(address, 11, 15); // Depths at which the submarine starts getting damaged. This is a 2d vector. 
		WriteFloat(submarineCrushDepths, negativeBounds, 2);
		WriteFloat((float*)(address + 29), negativeBounds); // This is the third crush depth value 
	}
	else {
		auto address = MemScanner::FindPatternBmh("4c 89 ad ? ? ? ? 44 88 ad ? ? ? ? c7 85");
		*(float*)(address + 20) = negativeBounds;

		float* submarineMaxDepth = GetFloatAddressRipFromPattern("f3 0f 10 35 ? ? ? ? 48 8b da 0f 28 c1 0f c6 c1");
		WriteFloat(submarineMaxDepth, negativeBounds);

		address = MemScanner::FindPatternBmh("80 bb ? ? ? ? 00 0f 84 ? ? ? ? 48 8b cf e8 ? ? ? ? 84 c0 74");
		// Like the Enhanced patch, we want to force the game to always use our values.
		*(uint8_t*)(address - 39) = 0x90;
		*(uint8_t*)(address - 38) = 0x90;

		*(uint8_t*)(address - 31) = 0x00;

		// These are the crush depth values. In Legacy, they are all inlined.
		WriteFloat((float*)(address - 24), negativeBounds);
		WriteFloat((float*)(address - 14), negativeBounds);
		WriteFloat((float*)(address - 4), negativeBounds);
	}
#pragma endregion

	std::string msg = "Initial Patch Successful!\n";
	Logging(msg);
}

void FatalErrorExit() {
	Logging("FATAL ERROR, EXITING...");

	MessageBoxA(
		nullptr,
		"FATAL ERROR.\nCheck the Log for details.",
		"NoBoundaryLimitsEnhanced",
		MB_OK | MB_ICONERROR
	);

	exit(1);
}

void WriteFloat(float* targetAddr, float value, int32_t count) {
	DWORD oldProtect;

#if _DEBUG
	std::stringstream ss;
	ss << std::hex << std::showbase << targetAddr;
	std::string s = ss.str();
	Logging("\nWriteFloat at 0x" + s);
	Logging("Old Values: ");
	for (int i = 0; i < count; i++) {
		Logging( std::to_string(*(targetAddr + i)) + " ");
	}
#endif
	
	VirtualProtect(targetAddr, sizeof(float) * count, PAGE_EXECUTE_READWRITE, &oldProtect);
	std::fill_n(targetAddr, count, value);
	VirtualProtect(targetAddr, sizeof(float) * count, oldProtect, &oldProtect);

#if _DEBUG
	Logging("\nNew Values: ");
	for (int i = 0; i < count; i++) {
		Logging(std::to_string(*(targetAddr + i)) + " ");
	}
#endif
}

float* GetFloatAddressRipFromAddress(uint8_t* address, int32_t offset1, int32_t offset2) {
	return (float*)(*reinterpret_cast<int32_t*>(address + offset1) + address + offset2);
}

float* GetFloatAddressRipFromPattern(const std::string& patternStr, int32_t offset1, int32_t offset2) {
	auto address = MemScanner::FindPatternBmh(patternStr);
	return GetFloatAddressRipFromAddress(address, offset1, offset2);
}

float* GetFloatAddressRipFromPattern(const std::string& patternStr, uint8_t* startAddress, int32_t offset1, int32_t offset2) {
	auto address = MemScanner::FindPatternBmh(patternStr, startAddress);
	return GetFloatAddressRipFromAddress(address, offset1, offset2);
}

// 4 and 8 are used as default, as they are the most common offsets when dealing with floats in this case.
float* GetFloatAddressRipFromPattern(const std::string& patternStr, uint8_t* startAddress) {
	return GetFloatAddressRipFromPattern(patternStr, startAddress, 4, 8);
}

float* GetFloatAddressRipFromPattern(const std::string& patternStr) {
	return GetFloatAddressRipFromPattern(patternStr, 4, 8);
}

void LateInitPatches() {
	WriteFloat(g_negativeCameraBoundsPtr, negativeBounds, 4);
	WriteFloat(g_positiveCameraBoundsPtr, positiveBounds, 4);

	WriteFloat(g_negativePlayerBoundsPtr, negativeBounds, 4);
	WriteFloat(g_positivePlayerBoundsPtr, positiveBounds, 4);

	WriteFloat(g_negativeTaskBoundsPtr, negativeBounds, 4);
	WriteFloat(g_negativeTaskBoundsSrcPtr, negativeBounds, 4);
	WriteFloat(g_negativeTaskBoundsDstPtr, negativeBounds, 4);

	WriteFloat(g_positiveTaskBoundsPtr, positiveBounds, 4);
	WriteFloat(g_positiveTaskBoundsSrcPtr, positiveBounds, 4);
	WriteFloat(g_positiveTaskBoundsDstPtr, positiveBounds, 4);

	WriteFloat(g_boundaryVector1, positiveBounds, 3);
	WriteFloat(g_boundaryVector2, positiveBounds, 3);

	WriteFloat(g_positiveGlobalBoundary, positiveBounds);
	WriteFloat(g_positiveGlobalBoundaries2dVect, positiveBounds, 2);
	WriteFloat(g_negativeGlobalBoundary, negativeBounds);
	WriteFloat(g_negativeGlobalBoundaries2dVect, negativeBounds, 2);

	WriteFloat(g_negativeExplosiveBoundary, negativeBounds, 4);
	WriteFloat(g_positiveExplosiveBoundary, positiveBounds, 4);
}