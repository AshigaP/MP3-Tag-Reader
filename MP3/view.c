#include<stdio.h>
#include<string.h>
#include<stdlib.h>
void view(FILE *fptr)// Function to read and display MP3 tag information
{
    fseek(fptr,10,SEEK_SET);// Skips the 10-byte header
    char tag[5];// Stores the four-character of tag and its null terminator
    unsigned int size,newsize;
    int count=0;
    while(count<6)// Loops through six tags
    {
        fread(tag,1,4,fptr);// Reads the four-character of tag
        tag[4]=0;// Adds a null terminator to make tag a valid string
        fread(&size,1,4,fptr);// Reads the four-byte size

       
        newsize=((size&0x000000FF)<<24)|((size&0x0000FF00)<<8)|((size&0x00FF0000)>>8)|((size&0xFF000000)>>24);//convert to little endian
        
        fseek(fptr,3,SEEK_CUR);// Skips the three-byte flags
         char data[newsize]; // Allocates memory for the  data
        fread(data,1,newsize-1,fptr);//reads the data
        data[newsize-1]=0;// Adds a null terminator to the text data
        if(!(strcmp(tag,"TIT2")))// Checks whether the tag contains the title
        {
            printf("Title : %s\n",data);
        }
        else if(!(strcmp(tag,"TYER")))// Checks whether the tag contains year
        {
            printf("Year: %s\n",data);
        }
        else if(!(strcmp(tag,"TPE1")))// Checks whether the tag contains the artist
        {
            printf("Artist : %s\n",data);
        }
        else if(!(strcmp(tag,"TALB")))// Checks whether the tag contains the album
        {
            printf("Album : %s\n",data);
        }
        else if(!(strcmp(tag,"TCON")))// Checks whether the tag contains the genre
        {
            printf("Genre : %s\n",data);
        }
        else if(!(strcmp(tag,"COMM")))// Checks whether the tag contains the comment
        {
            printf("Comment : %s\n",data);
        }
        count++;

    }
}