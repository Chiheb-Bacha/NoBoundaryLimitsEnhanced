#include "pch.h"

bool g_isEnhanced = false;

float g_planeMaxSpeed = 0.0f;
float g_entityMaxSpeed = 0.0f;

void SetIsEnhanced() {
	g_isEnhanced = [] {
		char path[MAX_PATH];
		GetModuleFileNameA(GetModuleHandleA(nullptr), path, MAX_PATH);

		const char* filename = strrchr(path, '\\');
		filename = filename ? filename + 1 : path;

		return (_stricmp(filename, "GTA5_Enhanced.exe") == 0);
	}();
}

void InitGlobals() {
	g_planeMaxSpeed = *g_planeMaxSpeedPtr;
	g_entityMaxSpeed = *g_entityMaxSpeedPtr;
}