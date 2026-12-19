#include <stdio.h>
#include <time.h>
#include <sys/stat.h>
#include "vector.h"
#include "framebuffer.h"
#include "mesh.h"
#include "renderer.h"
#include "scene_config.h"

static FrameBuffer frameBuffer;
static Mesh cubeMesh;

static void createOutputDirectories(void)
{
    mkdir("output", 0777);
    mkdir("output/level1", 0777);
    mkdir("output/level2", 0777);
}

static int saveFrame(int level, int frameNumber)
{
    char filename[128];
    const char *directory;

    if (level == 1)
    {
        directory = "output/level1";
    }
    else
    {
        directory = "output/level2";
    }

    snprintf(filename, sizeof(filename), "%s/frame_%03d.ppm", directory, frameNumber);
    if (!saveFrameBufferPPM(&frameBuffer, filename))
    {
        printf("Не удалось сохранить файл %s\n", filename);
        return 0;
    }

    return 1;
}

static void renderCubeAnimation(int level)
{
    int frameNumber;
    double angle;
    clock_t startTime;
    double elapsedTime;

    startTime = clock();

    for (frameNumber = 0; frameNumber < FRAME_COUNT; frameNumber++)
    {
        angle = 2.0 * PI_VALUE * (double)frameNumber / (double)FRAME_COUNT;
        clearFrameBuffer(&frameBuffer,
                         makeColor(BACKGROUND_RED, BACKGROUND_GREEN, BACKGROUND_BLUE));

        if (level == 1)
        {
            renderWireCube(&frameBuffer, &cubeMesh, angle, ROTATION_TILT);
        }
        else
        {
            renderSolidCube(&frameBuffer, &cubeMesh, angle, ROTATION_TILT);
        }

        if (!saveFrame(level, frameNumber))
        {
            return;
        }
    }

    elapsedTime = (double)(clock() - startTime) / (double)CLOCKS_PER_SEC;
    printf("Уровень %d: сохранено %d кадров, %d треугольников, %.3f с\n",
           level, FRAME_COUNT, cubeMesh.triangleCount, elapsedTime);
}

int main(void)
{
    clock_t totalStart;
    double totalTime;

    totalStart = clock();
    createOutputDirectories();

    if (!buildCubeMesh(&cubeMesh))
    {
        printf("Ошибка построения куба.\n");
        return 1;
    }

    printf("Лабораторная работа №2: уровни 1 и 2, язык C\n");
    printf("Размер кадра: %d x %d, кадров на уровень: %d\n\n",
           IMAGE_WIDTH, IMAGE_HEIGHT, FRAME_COUNT);

    renderCubeAnimation(1);
    renderCubeAnimation(2);

    totalTime = (double)(clock() - totalStart) / (double)CLOCKS_PER_SEC;
    printf("\nГотово. Созданы две последовательности кадров.\n");
    printf("Всего кадров: %d. Время выполнения: %.3f с.\n",
           FRAME_COUNT * 2, totalTime);
    printf("Файлы находятся в папке output/. Для создания GIF выполните make gif.\n");

    return 0;
}
