#include <stdio.h>
#include "framebuffer.h"

#define INITIAL_DEPTH 1.0

Color makeColor(int red, int green, int blue)
{
    Color color;

    if (red < 0) red = 0;
    if (red > MAX_COLOR_COMPONENT) red = MAX_COLOR_COMPONENT;
    if (green < 0) green = 0;
    if (green > MAX_COLOR_COMPONENT) green = MAX_COLOR_COMPONENT;
    if (blue < 0) blue = 0;
    if (blue > MAX_COLOR_COMPONENT) blue = MAX_COLOR_COMPONENT;

    color.r = (unsigned char)red;
    color.g = (unsigned char)green;
    color.b = (unsigned char)blue;
    return color;
}

void clearFrameBuffer(FrameBuffer *frameBuffer, Color background)
{
    int x;
    int y;

    for (y = 0; y < IMAGE_HEIGHT; y++)
    {
        for (x = 0; x < IMAGE_WIDTH; x++)
        {
            frameBuffer->color[y][x] = background;
            frameBuffer->depth[y][x] = INITIAL_DEPTH;
        }
    }
}

void putPixel(FrameBuffer *frameBuffer, int x, int y, Color color)
{
    if (x < 0 || x >= IMAGE_WIDTH || y < 0 || y >= IMAGE_HEIGHT)
    {
        return;
    }

    frameBuffer->color[y][x] = color;
}

int saveFrameBufferPPM(const FrameBuffer *frameBuffer, const char *filename)
{
    FILE *file;
    unsigned char row[IMAGE_WIDTH * 3];
    int x;
    int y;
    int index;

    file = fopen(filename, "wb");
    if (file == NULL)
    {
        return 0;
    }

    fprintf(file, "P6\n%d %d\n%d\n", IMAGE_WIDTH, IMAGE_HEIGHT, MAX_COLOR_COMPONENT);

    for (y = 0; y < IMAGE_HEIGHT; y++)
    {
        for (x = 0; x < IMAGE_WIDTH; x++)
        {
            index = x * 3;
            row[index] = frameBuffer->color[y][x].r;
            row[index + 1] = frameBuffer->color[y][x].g;
            row[index + 2] = frameBuffer->color[y][x].b;
        }

        if (fwrite(row, sizeof(unsigned char), IMAGE_WIDTH * 3, file) != IMAGE_WIDTH * 3)
        {
            fclose(file);
            return 0;
        }
    }

    fclose(file);
    return 1;
}
