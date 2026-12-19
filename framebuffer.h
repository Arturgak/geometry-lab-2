#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#define IMAGE_WIDTH 640
#define IMAGE_HEIGHT 480
#define MAX_COLOR_COMPONENT 255

typedef struct
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

typedef struct
{
    Color color[IMAGE_HEIGHT][IMAGE_WIDTH];
    double depth[IMAGE_HEIGHT][IMAGE_WIDTH];
} FrameBuffer;

Color makeColor(int red, int green, int blue);
void clearFrameBuffer(FrameBuffer *frameBuffer, Color background);
void putPixel(FrameBuffer *frameBuffer, int x, int y, Color color);
int saveFrameBufferPPM(const FrameBuffer *frameBuffer, const char *filename);

#endif
