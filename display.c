#include "util.h"
#include "pointcloud.h"

int main(int argc, char const *argv[])
{
    List pointCloudData;
    int width;
    //FILE *input;
    
    printf("Hello! \n");
    //input = fopen("testPB.xyz", "r");

    readPointCloudData(stdin, &width, &pointCloudData); //hard code input for now.
    imagePointCloud( &pointCloudData , width ,"outputfile");
    printf("You made it! \n");

    return 0;
}
