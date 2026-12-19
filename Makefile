app: main.o vector.o matrix.o mesh.o framebuffer.o renderer.o
	gcc main.o vector.o matrix.o mesh.o framebuffer.o renderer.o -o app -lm

main.o: main.c vector.h framebuffer.h mesh.h renderer.h scene_config.h
	gcc -c main.c

vector.o: vector.c vector.h
	gcc -c vector.c

matrix.o: matrix.c matrix.h vector.h scene_config.h
	gcc -c matrix.c

mesh.o: mesh.c mesh.h vector.h framebuffer.h
	gcc -c mesh.c

framebuffer.o: framebuffer.c framebuffer.h
	gcc -c framebuffer.c

renderer.o: renderer.c renderer.h matrix.h mesh.h framebuffer.h vector.h scene_config.h
	gcc -c renderer.c

run: app
	./app

gif: app
	./app
	ffmpeg -y -framerate 12 -i output/level1/frame_%03d.ppm -filter_complex "[0:v]fps=12,scale=640:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse" -loop 0 output/level1.gif
	ffmpeg -y -framerate 12 -i output/level2/frame_%03d.ppm -filter_complex "[0:v]fps=12,scale=640:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse" -loop 0 output/level2.gif

clean:
	rm -f *.o app
