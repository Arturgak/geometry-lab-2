#ifndef MATRIX_H
#define MATRIX_H

#include "vector.h"

typedef struct
{
    double m[4][4];
} Matrix4;

typedef struct
{
    double x;
    double y;
    double z;
    double w;
} Vec4;

Matrix4 identityMatrix(void);
Matrix4 multiplyMatrices(Matrix4 left, Matrix4 right);
Vec4 transformVector(Matrix4 matrix, Vec4 vector);
Matrix4 rotationXMatrix(double angle);
Matrix4 rotationYMatrix(double angle);
Matrix4 lookAtMatrix(Vec3 eye, Vec3 target, Vec3 up);
Matrix4 perspectiveMatrix(double fieldOfView, double aspect, double nearPlane, double farPlane);

#endif
