#ifndef MESH_H
#define MESH_H

#include "vector.h"
#include "framebuffer.h"

#define CUBE_VERTEX_COUNT 8
#define CUBE_TRIANGLE_COUNT 12

typedef struct
{
    Vec3 position;
} Vertex;

typedef struct
{
    int a;
    int b;
    int c;
    Color material;
} Triangle;

typedef struct
{
    Vertex vertices[CUBE_VERTEX_COUNT];
    Triangle triangles[CUBE_TRIANGLE_COUNT];
    int vertexCount;
    int triangleCount;
} Mesh;

int buildCubeMesh(Mesh *mesh);

#endif
