#pragma once
#include "Math/vec.h"

class NRune
{
public:
	static void RegisterFunctions();
	static bool ClipJointBox(const vec4* planes, const vec3& start, const vec3& end, float radius, float& fraction, vec3& normal);
};
