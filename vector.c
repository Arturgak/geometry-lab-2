#include <math.h>
#include "vector.h"

Vec3 vec3(double x, double y, double z)
{
    Vec3 result;

    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

Vec3 addVec3(Vec3 a, Vec3 b)
{
    return vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

Vec3 subtractVec3(Vec3 a, Vec3 b)
{
    return vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

Vec3 scaleVec3(Vec3 value, double factor)
{
    return vec3(value.x * factor, value.y * factor, value.z * factor);
}

double dotVec3(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 crossVec3(Vec3 a, Vec3 b)
{
    return vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

double lengthVec3(Vec3 value)
{
    return sqrt(dotVec3(value, value));
}

Vec3 normalizeVec3(Vec3 value)
{
    double length;

    length = lengthVec3(value);
    if (length < 1.0e-12)
    {
        return vec3(0.0, 0.0, 0.0);
    }

    return scaleVec3(value, 1.0 / length);
}
