#include "pch.h"
#include "Globals.h"

float* g_planeMaxSpeedPtr = nullptr;
float* g_entityMaxSpeedPtr = nullptr;

float* g_negativeCameraBoundsPtr = nullptr;
float* g_positiveCameraBoundsPtr = nullptr;

float* g_negativePlayerBoundsPtr = nullptr;
float* g_positivePlayerBoundsPtr = nullptr;

float* g_negativeTaskBoundsPtr = nullptr;
float* g_negativeTaskBoundsSrcPtr = nullptr;
float* g_negativeTaskBoundsDstPtr = nullptr;

float* g_positiveTaskBoundsPtr = nullptr;
float* g_positiveTaskBoundsSrcPtr = nullptr;
float* g_positiveTaskBoundsDstPtr = nullptr;

float* g_boundaryVector1 = nullptr;
float* g_boundaryVector2 = nullptr;

float* g_positiveGlobalBoundary = nullptr;
float* g_positiveGlobalBoundaries2dVect = nullptr;
float* g_negativeGlobalBoundary = nullptr;
float* g_negativeGlobalBoundaries2dVect = nullptr;

float* g_negativeExplosiveBoundary = nullptr;
float* g_positiveExplosiveBoundary = nullptr;

void InitPointers() {
	if (g_isEnhanced) {

		g_planeMaxSpeedPtr = GetFloatAddressRipFromPattern("f3 0f 10 0d ? ? ? ? f3 0f 58 c8 f3 0f 5f ca");
		g_entityMaxSpeedPtr = GetFloatAddressRipFromPattern("f3 0f 10 15 ? ? ? ? f3 0f 5e d0 f3 0f 59 15 ? ? ? ? 0f 57 c0");

		auto address = MemScanner::FindPatternBmh("0f 28 1d ? ? ? ? 0f c2 da 02 0f c2 15");
		g_negativeCameraBoundsPtr = GetFloatAddressRipFromAddress(address, 3, 7);
		g_positiveCameraBoundsPtr = GetFloatAddressRipFromAddress(address, 14, 19);

		address = MemScanner::FindPatternBmh("0f 54 c1 0f 50 c0 f6 d0 a8 03 0f 95 c0 c3");
		g_negativePlayerBoundsPtr = GetFloatAddressRipFromAddress(address, -16, -12);
		g_positivePlayerBoundsPtr = GetFloatAddressRipFromAddress(address, -5, 0);

		address = MemScanner::FindPatternBmh("48 8b 8f ? ? ? ? 80 a1 ? ? ? ? ? 48 c7 81 ? ? ? ? 00 00 00 00 48 81 c1 ? ? ? ? 31 db e9");
		address = MemScanner::FindPatternBmh("0f 28 05 ? ? ? ? 0f 29 05", address);
		g_negativeTaskBoundsSrcPtr = GetFloatAddressRipFromAddress(address, 3, 7);
		g_negativeTaskBoundsPtr = GetFloatAddressRipFromAddress(address, 10, 14);
		address = MemScanner::FindPatternBmh("0f 28 05 ? ? ? ? 0f 29 05", address + 14);
		g_positiveTaskBoundsSrcPtr = GetFloatAddressRipFromAddress(address, 3, 7);
		g_positiveTaskBoundsPtr = GetFloatAddressRipFromAddress(address, 10, 14);
		address = MemScanner::FindPatternBmh("0f 28 05 ? ? ? ? 0f 29 05", address + 14);
		g_negativeTaskBoundsDstPtr = GetFloatAddressRipFromAddress(address, 10, 14);
		g_positiveTaskBoundsDstPtr = GetFloatAddressRipFromAddress(address, 24, 28);

		g_boundaryVector1 = GetFloatAddressRipFromPattern("0f 28 05 ? ? ? ? 0f 29 46 ? 48 c7 46 ? ? ? ? ? 0f 57 c9", 3, 7);
		g_boundaryVector2 = GetFloatAddressRipFromPattern("83 e0 fb 41 83 e0 04 41 09 c0 66 44 89 05", 22, 26);

		address = MemScanner::FindPatternBmh("0f 10 05 ? ? ? ? 66 0f 3a 21 05 ? ? ? ? 20");
		g_positiveGlobalBoundaries2dVect = GetFloatAddressRipFromAddress(address, 3, 7);
		g_positiveGlobalBoundary = GetFloatAddressRipFromAddress(address, 12, 17);
		g_negativeGlobalBoundaries2dVect = GetFloatAddressRipFromAddress(address, 30, 34);
		g_negativeGlobalBoundary = GetFloatAddressRipFromAddress(address, 39, 44);

		address = MemScanner::FindPatternBmh("0f 58 c6 0f 28 0d ? ? ? ? 0f c2 c8 02 0f 28 d0");
		g_negativeExplosiveBoundary = GetFloatAddressRipFromAddress(address, 6, 10);
		g_positiveExplosiveBoundary = GetFloatAddressRipFromAddress(address, 20, 25);

	}
	else {

		g_planeMaxSpeedPtr = GetFloatAddressRipFromPattern(" 4c 89 6d ? 44 89 6d ? 44 88 6c 24 ? f3 0f 11 4d", -14, -10);
		g_entityMaxSpeedPtr = GetFloatAddressRipFromPattern("f3 0f 10 35 ? ? ? ? 21 88 ? ? ? ? 48 8b 87");

		auto address = MemScanner::FindPatternBmh("3c 07 0f 94 c1 0f 50 c0 83 e0 07 3c 07 0f 94 c2");
		g_negativeCameraBoundsPtr = GetFloatAddressRipFromAddress(address, -12, -8);
		g_positiveCameraBoundsPtr = GetFloatAddressRipFromAddress(address, -23, -18);

		address = MemScanner::FindPatternBmh("0f c2 05 ? ? ? ? 02 0f 50 c0 0f 28 05 ? ? ? ? 83 e0 03");
		g_positivePlayerBoundsPtr = GetFloatAddressRipFromAddress(address, 3, 8);
		g_negativePlayerBoundsPtr = GetFloatAddressRipFromAddress(address, 14, 18);
		
		address = MemScanner::FindPatternBmh("0f 57 c9 49 8b ce 0f 29 4d ? 44 0f 28 c8 e8");
		address = MemScanner::FindPatternBmh("0f 28 ? ? ? ? ? 83 c8", address);
		g_negativeTaskBoundsSrcPtr = GetFloatAddressRipFromAddress(address, 3, 7);
		g_negativeTaskBoundsPtr = GetFloatAddressRipFromAddress(address, 13, 17);
		address = MemScanner::FindPatternBmh("0f 28 ? ? ? ? ? 83 c8", address + 17);
		g_positiveTaskBoundsSrcPtr = GetFloatAddressRipFromAddress(address, 3, 7);
		g_positiveTaskBoundsPtr = GetFloatAddressRipFromAddress(address, 13, 17);
		address = MemScanner::FindPatternBmh("0f 29 1d ? ? ? ? 0f 29 25", address + 17);
		g_negativeTaskBoundsDstPtr = GetFloatAddressRipFromAddress(address, 3, 7);
		g_positiveTaskBoundsDstPtr = GetFloatAddressRipFromAddress(address, 10, 14);

		g_boundaryVector1 = GetFloatAddressRipFromPattern("f3 0f 10 0d ? ? ? ? f3 41 0f 10 5e", -4, 0);
		g_boundaryVector2 = GetFloatAddressRipFromPattern("48 8d 1d ? ? ? ? 45 8d 75 ? 66 44 89 65", 3, 7) - 2;

		address = MemScanner::FindPatternBmh("c6 05 ? ? ? ? 01 0f 14 d9 0f 28 e9 0f 28 d1");
		g_positiveGlobalBoundaries2dVect = GetFloatAddressRipFromAddress(address, 23, 27);
		g_positiveGlobalBoundary = GetFloatAddressRipFromAddress(address, 31, 35);
		g_negativeGlobalBoundaries2dVect = GetFloatAddressRipFromAddress(address, -20, -16);
		g_negativeGlobalBoundary = GetFloatAddressRipFromAddress(address, -12, -8);

		address = MemScanner::FindPatternBmh("83 e0 ? 3c ? 0f c2 c6 02 0f 50 c0 41 0f 94 c1");
		g_negativeExplosiveBoundary = GetFloatAddressRipFromAddress(address, -4, 0);
		g_positiveExplosiveBoundary = GetFloatAddressRipFromAddress(address, -15, -10);

	}
}

inline bool NonZero(const float* p)
{
	return *p != 0.0f;
}

bool AreAllBoundariesNonZero()
{
	return
		NonZero(g_planeMaxSpeedPtr) &&
		NonZero(g_entityMaxSpeedPtr) &&

		NonZero(g_negativeCameraBoundsPtr) &&
		NonZero(g_positiveCameraBoundsPtr) &&

		NonZero(g_negativePlayerBoundsPtr) &&
		NonZero(g_positivePlayerBoundsPtr) &&

		NonZero(g_negativeTaskBoundsPtr) &&
		NonZero(g_negativeTaskBoundsSrcPtr) &&
		NonZero(g_negativeTaskBoundsDstPtr) &&

		NonZero(g_positiveTaskBoundsPtr) &&
		NonZero(g_positiveTaskBoundsSrcPtr) &&
		NonZero(g_positiveTaskBoundsDstPtr) &&

		NonZero(g_boundaryVector1) &&
		NonZero(g_boundaryVector2) &&

		NonZero(g_positiveGlobalBoundary) &&
		NonZero(g_positiveGlobalBoundaries2dVect) &&
		NonZero(g_negativeGlobalBoundary) &&
		NonZero(g_negativeGlobalBoundaries2dVect) &&

		NonZero(g_negativeExplosiveBoundary) &&
		NonZero(g_positiveExplosiveBoundary);
}