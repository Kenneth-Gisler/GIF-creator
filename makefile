display: display.o pointcloud.o util.o bmp.o
	gcc -g -Wall display.o pointcloud.o util.o bmp.o -o display -lm
dispaly.o: dispaly.c
	gcc -g -Wall display -c pointcloud.c util.c
pointcloud.o: pointcloud.c pointcloud.h
	gcc -g -Wall -c pointcloud.c util.c bmp.c
util.o:util.c util.h
	gcc -g -Wall -c util.c
bmp.c:bmp.c bmp.h
	gcc -g -Wall -c bmp.c

clean:
	rm -f display.o pointcloud.o util.o bmp.o display