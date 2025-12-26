#pragma once

extern float* g_planeMaxSpeedPtr;
extern float* g_entityMaxSpeedPtr;

extern float* g_negativeCameraBoundsPtr;
extern float* g_positiveCameraBoundsPtr;

extern float* g_negativePlayerBoundsPtr;
extern float* g_positivePlayerBoundsPtr;

extern float* g_negativeTaskBoundsPtr;
extern float* g_negativeTaskBoundsSrcPtr;
extern float* g_negativeTaskBoundsDstPtr;

extern float* g_positiveTaskBoundsPtr;
extern float* g_positiveTaskBoundsSrcPtr;
extern float* g_positiveTaskBoundsDstPtr;

extern float* g_boundaryVector1;
extern float* g_boundaryVector2;

extern float* g_positiveGlobalBoundary;
extern float* g_positiveGlobalBoundaries2dVect;
extern float* g_negativeGlobalBoundary;
extern float* g_negativeGlobalBoundaries2dVect;

extern float* g_negativeExplosiveBoundary;
extern float* g_positiveExplosiveBoundary;

void InitPointers();

bool AreAllBoundariesNonZero();