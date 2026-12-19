#include "mesh.h"

static void addTriangle(Mesh *mesh, int a, int b, int c, Color material)
{
    Triangle *triangle;

    triangle = &mesh->triangles[mesh->triangleCount];
    triangle->a = a;
    triangle->b = b;
    triangle->c = c;
    triangle->material = material;
    mesh->triangleCount++;
}

int buildCubeMesh(Mesh *mesh)
{
    mesh->vertexCount = CUBE_VERTEX_COUNT;
    mesh->triangleCount = 0;

    mesh->vertices[0].position = vec3(-1.0, -1.0, -1.0);
    mesh->vertices[1].position = vec3( 1.0, -1.0, -1.0);
    mesh->vertices[2].position = vec3( 1.0,  1.0, -1.0);
    mesh->vertices[3].position = vec3(-1.0,  1.0, -1.0);
    mesh->vertices[4].position = vec3(-1.0, -1.0,  1.0);
    mesh->vertices[5].position = vec3( 1.0, -1.0,  1.0);
    mesh->vertices[6].position = vec3( 1.0,  1.0,  1.0);
    mesh->vertices[7].position = vec3(-1.0,  1.0,  1.0);

    addTriangle(mesh, 4, 5, 6, makeColor(220, 75, 65));
    addTriangle(mesh, 4, 6, 7, makeColor(220, 75, 65));

    addTriangle(mesh, 1, 3, 2, makeColor(65, 145, 225));
    addTriangle(mesh, 1, 0, 3, makeColor(65, 145, 225));

    addTriangle(mesh, 5, 1, 2, makeColor(235, 170, 55));
    addTriangle(mesh, 5, 2, 6, makeColor(235, 170, 55));

    addTriangle(mesh, 0, 4, 7, makeColor(70, 190, 125));
    addTriangle(mesh, 0, 7, 3, makeColor(70, 190, 125));

    addTriangle(mesh, 3, 7, 6, makeColor(175, 105, 220));
    addTriangle(mesh, 3, 6, 2, makeColor(175, 105, 220));

    addTriangle(mesh, 0, 1, 5, makeColor(65, 190, 200));
    addTriangle(mesh, 0, 5, 4, makeColor(65, 190, 200));

    return mesh->triangleCount == CUBE_TRIANGLE_COUNT;
}
