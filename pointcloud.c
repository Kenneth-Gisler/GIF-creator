#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"
#include "pointcloud.h"
#include "bmp.h"
#include <math.h>

 /*This function takes in a series of long floats that 
    represent an X Y point and then a height tied to it.
    It reads from a standard input stream.

    Outputs (to standard output stream): 
    1. The points with the smallest value
    2. The point with the largest value
    3. The average value of the points provided 
 */
void stat1(){
    
    long double cX, cY, cZ, maxZ, smlZ, smlX, smlY, maxX,maxY, avg = 0; //declare the variables

    long double step = 0.0; //this is used to know how many inputs are given.
    //IE how many sets of three numbers basically. 

    while(scanf("%Lf %Lf %Lf", &cX, &cY, &cZ) == 3){ //goes untill an error is encountered
        
        if(step == 0){ //if it's the first step it sets up the variables
            maxZ = cZ;
            maxX = cX;
            maxY = cY;
            smlX = cX;
            smlY = cY;
            smlZ = cZ;
        }else{ //otherwise
            
            if(cZ > maxZ){ //it sees if the current values are larger
                maxZ = cZ;
                maxX = cX;
                maxY = cY;
            }else if(cZ < smlZ){ //or smaller
                smlZ = cZ;
                smlX = cX;
                smlY = cY;
            } //and saves them to the proper variables.
            //if they are the same values nothing is changed and the first 
            //instance is kept.

        }

        avg = avg + cZ; //tallies up the average
        step = step + 1.0; //increments the steps to use later
        
    }

    if(step != 0){ //if there was at least one step then
        avg = avg / step; //it caluculates the average and displays the values needed
        printf("The average height was: %.20Lf \n", avg );
        printf("The largest height was: %.20Lf , at X: %.2Lf , Y: %.2Lf \n",maxZ,maxX,maxY);
        printf("The smallest height was: %.20Lf, at X: %.2Lf, Y: %.2Lf \n", smlZ,smlX, smlY);
        
    }else{
        printf("The average height was: -1 \n" ); //if something went wrong and no steps where taken it outputs -1 for all 
        printf("The largest height was: -1 , at X: -1 , Y: -1 \n"); //values
        printf("The smallest height was: -1, at X: -1, Y: -1 \n");
        
    }
   
}

void readPointCloudData( FILE *stream, int *rasterWidth, List* pc ){
    
    //printf("We entered into read PointCloud!! \n");
    
    fscanf(stream, "%d", rasterWidth); //get's the first line which should be the number of columbs
    //printf("you scanned, and it was: %d! \n", *rasterWidth);
    //printf("And is it still alive?\n");
    if(rasterWidth > 0){
        //int curCol = 0; I don't know if this is needed. 
        pcd_t point;
        //printf("So you got here then...\n");
        if(listInit( pc, sizeof(point))){ //see if the initialization of the array is a success and if so:
            double x,y,z;
            //long double z;
            //printf("But did we get here?\n");
            //int fun = 1;
            while(fscanf(stream,"%le %le %le", &x, &y, &z) == 3){
                //printf("Seems that way, and now we are in the loop WOW! Ur gunna see me a lot... :C, times printed: [%d] \n",fun);
                point.x = x;
                point.y = y;
                point.z = z;

                void *idk = &point;

                listAddEnd(pc, idk);
                //fun++;
            }
            //printf("WE LEFT THE LOOP BITCH! WOW! \n");
            fclose(stream);
            
        }else{
            //printf("And then shit the bed....\n");
            fclose(stream);
            //return 0;
        }

        
    }else{
        //printf("Uh... okay....");
        fclose(stream);
        //return 0;
    }

}

void imagePointCloud( List *l, int width, char *filename ){

    FILE *saveTo;
    saveTo = fopen(filename,"w");

    if(l->size > 0){
        int length = l->size / width;
        double maxX, maxY, minX, minY, maxZ, minZ;
        pcd_t *gotten = listGet(l,0);
        maxZ = gotten->z;
        minZ = gotten->z;
        maxX = gotten->x;
        minX = gotten->x;
        minY = gotten->y;
        maxY = gotten->y;

        double curX, curY, curZ;

        for(int i = 1; i < l->size; i++){
            gotten = listGet(l,i);
            curZ = gotten->z;

            if(curZ > maxZ){
                maxZ = curZ;
            }else if (curZ < minZ){
                minZ = curZ;
            }

            curX = gotten->x;
            if(curX > maxX){
                maxX = curX;
            }else if (curX < minX){
                minX = curX;
            }

            curY = gotten-> y;
            if(curY > maxY){
                maxY = curY;
            }else if (curY < minY){
                minY = curY;
            }

        }

        double xGap, yGap, zGap;
        xGap = maxX - minX;
        yGap = maxY - minY;
        zGap = maxZ - minZ;

        printf("The Y gap is: %lf \n", yGap);

        Bitmap *theMap = bm_create(length + 1,width + 1);

        //FILE *what = fopen("output.txt", "w");

        for(int i = 0; i < l->size; i++){
            gotten = listGet(l,i);

            int xPos = ( ceil( ((gotten->x - minX)/xGap)   * length));
            int yPos = ( ceil( ((gotten->y - minY)/yGap)   * width ));

            if(xPos > 0){
                xPos--;
            }

            if(yPos > 0){
                yPos--;
            }

            double colorPercent = ((gotten->z - minZ)/zGap);
            int colorVal = colorPercent * 256;
            unsigned int color = (colorVal << 16) | ( colorVal << 8) | colorVal;


            //fprintf(what,"x: %d y: %d color: %d, Unsigned thing? = Hex: %x Decimal: %d \n", xPos, yPos, colorVal, color, color);
            bm_set(theMap,xPos,yPos,color); 
        }

        //Zfclose(what);
        /*gotten = listGet(l,index);

        double z = gotten->z;
                //printf("What is the value of z? Its: %f", z);
        double singleColorValue = (z - min);
                //printf("The z minus the min = %d \n", singleColorValue);
        int value = (singleColorValue / largestGap) * 256;
                //printf("The value of singlecolorValue: %d \n", singleColorValue);
                
        unsigned int color = 0xff000000 | (value << 16) | (value << 8) | value;

        bm_set(theMap,i,j,color);*/

    
        bm_save(theMap,"out.gif");

    }else{
        fclose(saveTo);
    }

}

/*int main(int argc, char const *argv[])
{
    
    stat1();
    
    return 0;
}*/
