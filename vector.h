#ifndef VECTOR_H
#define VECTOR_H

typedef struct
{
    double x;
    double y;
    double z;
} Vec3;

Vec3 vec3(double x, double y, double z);
Vec3 addVec3(Vec3 a, Vec3 b);
Vec3 subtractVec3(Vec3 a, Vec3 b);
Vec3 scaleVec3(Vec3 value, double factor);
double dotVec3(Vec3 a, Vec3 b);
Vec3 crossVec3(Vec3 a, Vec3 b);
double lengthVec3(Vec3 value);
Vec3 normalizeVec3(Vec3 value);

#endif
