This is the secition b of the three part project.

The functions implemented where:
    -readPointCloudData
    -imagePointCloudData
    -allocateArray
    -listInit
    -listAddElement
    -listGet
the first two are within pointCloud.c and the rest are within Util.c
The H files of both contain the neccissary prototipes.


How to run:
    In a console that is looking at the directory containing this porject:
    do:
        make
        ./display < filename
    It will then process the file and output a file named "gif.out"

When you are done:
    Just type: 
        make clean
    into the consolse and it will be good to go 


About:
    -readPointCloud: this function reads from the input stream and populates a list wiht the data within.
    It requires that the first line has the number of colombs of the list. The rest of the lines must have
    double double double. 

    -imagePointcloud: this function takes a list that has been populated and generates an BitMap in grey scale. 
    The idea is it shows the rough height distribution of the inputs. With lgihter colors being the highest alt
    and greyer slash black being the lower values.

    -allocateArray: this is an unused function that would allocate enough emmory for a two dimentional array of doubles. It
    is just ther.

    -listInit: this initialized the List structer within this project. it takes in a pointer to the list and an integer that is 
    the size of the data type being stored. It makes it a list of length 10 and sets the max_element_size. 

    -listAddElement: Adds and element to the back of the list. If the list is full then it doubles the size of the list 
    and adds the element afterwords.

    -listGet: retrives the element at an index that is passed in. 

