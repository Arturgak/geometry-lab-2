#include <math.h>
#include "matrix.h"
#include "scene_config.h"

Matrix4 identityMatrix(void)
{
    Matrix4 result;
    int row;
    int column;

    for (row = 0; row < 4; row++)
    {
        for (column = 0; column < 4; column++)
        {
            result.m[row][column] = 0.0;
        }
        result.m[row][row] = 1.0;
    }

    return result;
}

Matrix4 multiplyMatrices(Matrix4 left, Matrix4 right)
{
    Matrix4 result;
    int row;
    int column;
    int index;

    for (row = 0; row < 4; row++)
    {
        for (column = 0; column < 4; column++)
        {
            result.m[row][column] = 0.0;
            for (index = 0; index < 4; index++)
            {
                result.m[row][column] += left.m[row][index] * right.m[index][column];
            }
        }
    }

    return result;
}

Vec4 transformVector(Matrix4 matrix, Vec4 vector)
{
    Vec4 result;
    double values[4];
    double output[4];
    int row;
    int column;

    values[0] = vector.x;
    values[1] = vector.y;
    values[2] = vector.z;
    values[3] = vector.w;

    for (row = 0; row < 4; row++)
    {
        output[row] = 0.0;
        for (column = 0; column < 4; column++)
        {
            output[row] += matrix.m[row][column] * values[column];
        }
    }

    result.x = output[0];
    result.y = output[1];
    result.z = output[2];
    result.w = output[3];
    return result;
}

Matrix4 rotationXMatrix(double angle)
{
    Matrix4 result;
    double cosine;
    double sine;

    result = identityMatrix();
    cosine = cos(angle);
    sine = sin(angle);
    result.m[1][1] = cosine;
    result.m[1][2] = -sine;
    result.m[2][1] = sine;
    result.m[2][2] = cosine;
    return result;
}

Matrix4 rotationYMatrix(double angle)
{
    Matrix4 result;
    double cosine;
    double sine;

    result = identityMatrix();
    cosine = cos(angle);
    sine = sin(angle);
    result.m[0][0] = cosine;
    result.m[0][2] = sine;
    result.m[2][0] = -sine;
    result.m[2][2] = cosine;
    return result;
}

Matrix4 lookAtMatrix(Vec3 eye, Vec3 target, Vec3 up)
{
    Matrix4 result;
    Vec3 forward;
    Vec3 side;
    Vec3 correctedUp;

    forward = normalizeVec3(subtractVec3(target, eye));
    side = normalizeVec3(crossVec3(forward, up));
    correctedUp = crossVec3(side, forward);

    result = identityMatrix();
    result.m[0][0] = side.x;
    result.m[0][1] = side.y;
    result.m[0][2] = side.z;
    result.m[0][3] = -dotVec3(side, eye);

    result.m[1][0] = correctedUp.x;
    result.m[1][1] = correctedUp.y;
    result.m[1][2] = correctedUp.z;
    result.m[1][3] = -dotVec3(correctedUp, eye);

    result.m[2][0] = -forward.x;
    result.m[2][1] = -forward.y;
    result.m[2][2] = -forward.z;
    result.m[2][3] = dotVec3(forward, eye);
    return result;
}

Matrix4 perspectiveMatrix(double fieldOfView, double aspect, double nearPlane, double farPlane)
{
    Matrix4 result;
    double tangent;

    tangent = tan(fieldOfView * PI_VALUE / DEGREES_PER_FULL_TURN);
    result = identityMatrix();
    result.m[0][0] = 1.0 / (aspect * tangent);
    result.m[1][1] = 1.0 / tangent;
    result.m[2][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    result.m[2][3] = -(2.0 * farPlane * nearPlane) / (farPlane - nearPlane);
    result.m[3][2] = -1.0;
    result.m[3][3] = 0.0;
    return result;
}
