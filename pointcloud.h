#ifndef POINTCLOUD_H
#define POINTCLOUD_H

#include <stdio.h>
#include <stdlib.h>

void stat1();

typedef struct{
    double x;
    double y;
    double z;
    double curWater;
    struct pcd_t *north;
    struct pcd_t *south;
    struct pcd_t *east;
    struct pcd_t *west;
}pcd_t;

void readPointCloudData( FILE *stream, int *rasterWidth, List* pc );

void imagePointCloud( List *l, int width ,char *filename );

#endif
