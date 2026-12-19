#include <math.h>
#include <stdlib.h>
#include "renderer.h"
#include "matrix.h"
#include "scene_config.h"

typedef struct
{
    double x;
    double y;
    double z;
} ScreenVertex;

static Matrix4 makeModelMatrix(double rotationAngle, double tiltAngle)
{
    Matrix4 rotationY;
    Matrix4 rotationX;

    rotationY = rotationYMatrix(rotationAngle);
    rotationX = rotationXMatrix(tiltAngle);
    return multiplyMatrices(rotationY, rotationX);
}

static Matrix4 makeMVPMatrix(double rotationAngle, double tiltAngle)
{
    Matrix4 model;
    Matrix4 view;
    Matrix4 projection;
    Vec3 cameraPosition;
    Vec3 target;
    Vec3 up;

    cameraPosition = vec3(CUBE_CAMERA_X, CUBE_CAMERA_Y, CUBE_CAMERA_Z);
    target = vec3(0.0, 0.0, 0.0);
    up = vec3(0.0, 1.0, 0.0);

    model = makeModelMatrix(rotationAngle, tiltAngle);
    view = lookAtMatrix(cameraPosition, target, up);
    projection = perspectiveMatrix(FIELD_OF_VIEW,
                                   (double)IMAGE_WIDTH / (double)IMAGE_HEIGHT,
                                   CAMERA_NEAR, CAMERA_FAR);

    // Сначала модель, затем камера, затем перспективная проекция.
    return multiplyMatrices(projection, multiplyMatrices(view, model));
}

static int projectVertex(Vec3 position, Matrix4 modelViewProjection, ScreenVertex *screenVertex)
{
    Vec4 input;
    Vec4 clip;
    double normalizedX;
    double normalizedY;
    double normalizedZ;

    input.x = position.x;
    input.y = position.y;
    input.z = position.z;
    input.w = 1.0;
    clip = transformVector(modelViewProjection, input);

    // Точки с w <= 0 находятся за камерой и не проецируются. 
    if (clip.w <= DEPTH_EPSILON)
    {
        return 0;
    }

    normalizedX = clip.x / clip.w;
    normalizedY = clip.y / clip.w;
    normalizedZ = clip.z / clip.w;

    screenVertex->x = (normalizedX + 1.0) * NDC_HALF_SCALE * (double)(IMAGE_WIDTH - 1);
    screenVertex->y = (1.0 - normalizedY) * NDC_HALF_SCALE * (double)(IMAGE_HEIGHT - 1);
    screenVertex->z = (normalizedZ + 1.0) * NDC_HALF_SCALE;
    return 1;
}

// Рисование одного отрезка алгоритмом Брезенхэма. 
static void drawLineBresenham(FrameBuffer *frameBuffer,
                              int x0, int y0, int x1, int y1, Color color)
{
    int dx;
    int dy;
    int sx;
    int sy;
    int error;
    int doubleError;

    dx = abs(x1 - x0);
    dy = -abs(y1 - y0);
    sx = (x0 < x1) ? 1 : -1;
    sy = (y0 < y1) ? 1 : -1;
    error = dx + dy;

    while (1)
    {
        putPixel(frameBuffer, x0, y0, color);

        if (x0 == x1 && y0 == y1)
        {
            break;
        }

        doubleError = 2 * error;
        if (doubleError >= dy)
        {
            error += dy;
            x0 += sx;
        }
        if (doubleError <= dx)
        {
            error += dx;
            y0 += sy;
        }
    }
}


static double edgeFunction(ScreenVertex first, ScreenVertex second, double x, double y)
{
    return (x - first.x) * (second.y - first.y) - (y - first.y) * (second.x - first.x);
}

// Закрашивание треугольника с проверкой Z-buffer. 
static void rasterizeTriangle(FrameBuffer *frameBuffer, ScreenVertex first, ScreenVertex second, ScreenVertex third, Color color)
{
    double area;
    double minValue;
    double maxValue;
    double sampleX;
    double sampleY;
    double weight0;
    double weight1;
    double weight2;
    double depth;
    int minX;
    int maxX;
    int minY;
    int maxY;
    int x;
    int y;

    area = edgeFunction(first, second, third.x, third.y);
    if (fabs(area) < DEPTH_EPSILON)
    {
        return;
    }

    minValue = fmin(first.x, fmin(second.x, third.x));
    maxValue = fmax(first.x, fmax(second.x, third.x));
    minX = (int)floor(minValue);
    maxX = (int)ceil(maxValue);

    minValue = fmin(first.y, fmin(second.y, third.y));
    maxValue = fmax(first.y, fmax(second.y, third.y));
    minY = (int)floor(minValue);
    maxY = (int)ceil(maxValue);

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;
    if (maxX >= IMAGE_WIDTH) maxX = IMAGE_WIDTH - 1;
    if (maxY >= IMAGE_HEIGHT) maxY = IMAGE_HEIGHT - 1;

    for (y = minY; y <= maxY; y++)
    {
        for (x = minX; x <= maxX; x++)
        {
            sampleX = (double)x + PIXEL_CENTER_OFFSET;
            sampleY = (double)y + PIXEL_CENTER_OFFSET;

            
            weight0 = edgeFunction(second, third, sampleX, sampleY) / area;
            weight1 = edgeFunction(third, first, sampleX, sampleY) / area;
            weight2 = edgeFunction(first, second, sampleX, sampleY) / area;

            if (weight0 >= -DEPTH_EPSILON &&
                weight1 >= -DEPTH_EPSILON &&
                weight2 >= -DEPTH_EPSILON)
            {
                depth = weight0 * first.z + weight1 * second.z + weight2 * third.z;

                // Меньшая глубина означает, что поверхность ближе к камере. 
                if (depth >= 0.0 && depth <= 1.0 && depth < frameBuffer->depth[y][x])
                {
                    frameBuffer->depth[y][x] = depth;
                    frameBuffer->color[y][x] = color;
                }
            }
        }
    }
}

void renderWireCube(FrameBuffer *frameBuffer, const Mesh *cube, double rotationAngle, double tiltAngle)
{
    static const int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };
    Matrix4 modelViewProjection;
    ScreenVertex projected[CUBE_VERTEX_COUNT];
    int valid[CUBE_VERTEX_COUNT];
    int edgeIndex;
    int firstIndex;
    int secondIndex;

    modelViewProjection = makeMVPMatrix(rotationAngle, tiltAngle);

    for (edgeIndex = 0; edgeIndex < cube->vertexCount; edgeIndex++)
    {
        valid[edgeIndex] = projectVertex(cube->vertices[edgeIndex].position, modelViewProjection, &projected[edgeIndex]);
    }

    for (edgeIndex = 0; edgeIndex < 12; edgeIndex++)
    {
        firstIndex = edges[edgeIndex][0];
        secondIndex = edges[edgeIndex][1];

        if (valid[firstIndex] && valid[secondIndex])
        {
            drawLineBresenham(frameBuffer,
                              (int)(projected[firstIndex].x + ROUNDING_OFFSET),
                              (int)(projected[firstIndex].y + ROUNDING_OFFSET),
                              (int)(projected[secondIndex].x + ROUNDING_OFFSET),
                              (int)(projected[secondIndex].y + ROUNDING_OFFSET),
                              makeColor(235, 240, 250));
        }
    }
}

void renderSolidCube(FrameBuffer *frameBuffer, const Mesh *cube,
                     double rotationAngle, double tiltAngle)
{
    Matrix4 model;
    Matrix4 modelViewProjection;
    Vec3 cameraPosition;
    Vec3 worldVertices[CUBE_VERTEX_COUNT];
    ScreenVertex screenVertices[CUBE_VERTEX_COUNT];
    Vec4 input;
    Vec4 transformed;
    Vec3 edgeA;
    Vec3 edgeB;
    Vec3 faceNormal;
    Vec3 faceCenter;
    Vec3 toCamera;
    Triangle triangle;
    int valid[CUBE_VERTEX_COUNT];
    int index;
    int triangleIndex;
    int firstIndex;
    int secondIndex;
    int thirdIndex;

    cameraPosition = vec3(CUBE_CAMERA_X, CUBE_CAMERA_Y, CUBE_CAMERA_Z);
    model = makeModelMatrix(rotationAngle, tiltAngle);
    modelViewProjection = makeMVPMatrix(rotationAngle, tiltAngle);

    // Один раз преобразуем все вершины куба в мировые и экранные координаты. 
    for (index = 0; index < cube->vertexCount; index++)
    {
        input.x = cube->vertices[index].position.x;
        input.y = cube->vertices[index].position.y;
        input.z = cube->vertices[index].position.z;
        input.w = 1.0;
        transformed = transformVector(model, input);
        worldVertices[index] = vec3(transformed.x, transformed.y, transformed.z);
        valid[index] = projectVertex(cube->vertices[index].position,
                                     modelViewProjection, &screenVertices[index]);
    }

    for (triangleIndex = 0; triangleIndex < cube->triangleCount; triangleIndex++)
    {
        triangle = cube->triangles[triangleIndex];
        firstIndex = triangle.a;
        secondIndex = triangle.b;
        thirdIndex = triangle.c;

        // Упрощённо отбрасываем треугольник, если его вершина находится за камерой.
        if (!valid[firstIndex] || !valid[secondIndex] || !valid[thirdIndex])
        {
            continue;
        }

        edgeA = subtractVec3(worldVertices[secondIndex], worldVertices[firstIndex]);
        edgeB = subtractVec3(worldVertices[thirdIndex], worldVertices[firstIndex]);
        faceNormal = normalizeVec3(crossVec3(edgeA, edgeB));

        faceCenter = scaleVec3(addVec3(addVec3(worldVertices[firstIndex], worldVertices[secondIndex]),
                                       worldVertices[thirdIndex]), 1.0 / 3.0);
        toCamera = subtractVec3(cameraPosition, faceCenter);

        // Backface Culling: оставляем грани, нормаль которых направлена к камере. 
        if (dotVec3(faceNormal, toCamera) <= 0.0)
        {
            continue;
        }
        rasterizeTriangle(frameBuffer, screenVertices[firstIndex], screenVertices[secondIndex], screenVertices[thirdIndex], triangle.material);
    }
}
