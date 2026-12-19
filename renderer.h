#ifndef RENDERER_H
#define RENDERER_H

#include "framebuffer.h"
#include "mesh.h"

void renderWireCube(FrameBuffer *frameBuffer, const Mesh *cube, double rotationAngle, double tiltAngle);
void renderSolidCube(FrameBuffer *frameBuffer, const Mesh *cube, double rotationAngle, double tiltAngle);

#endif
