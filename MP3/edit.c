#include<stdio.h>
#include<string.h>
#include<stdlib.h>
void edit(FILE *fptr,char *argv[])// Function to edit MP3 tag information
{
    FILE *fp =fopen("temp.mp3","w");// Opens a temporary file in write mode
    if(fp==NULL)
    {
        printf("fopen failed\n");// Checks whether the temporary file opened successfully
        return;
    }
    char str[10];// Declares an array to store the 10-byte of header
    fread(str,10,1,fptr);// Reads the 10-byte header from the original file
    fwrite(str,10,1,fp); // Copies the header into the temporary file
    
    char tag[5];// Stores the tags
    char flag[3];  // Stores the 2 byte of flags and 1 byte of null character
    
    unsigned int size,newsize;
    int found=0;
    do
    {
        fread(tag,1,4,fptr); // Reads the four-character tag
        tag[4]=0;// Adds a null terminator to make tag a valid C string
        fread(&size,1,4,fptr);// Reads the four-byte size
        newsize=((size&0x000000FF)<<24)|((size&0x0000FF00)<<8)|((size&0x00FF0000)>>8)|((size&0xFF000000)>>24);//converting to little endian
        fread(flag,1,3,fptr);// Reads the three-byte  flags
        char data[newsize-1];// Allocates an array for data
        fread(data,1,newsize-1,fptr);// Reads the data
        char tag_name[5];//array to store the tagnames

        //compare user given tag and proper tags of information,if same copy into tag_name
        if(!(strcmp(argv[3],"-t")))// Checks whether the title tag was given
        {
            strcpy(tag_name,"TIT2");
        }
        else if(!(strcmp(argv[3],"-a")))// Checks whether the artist tag was given
        {
            strcpy(tag_name,"TPE1");
        }
         else if(!(strcmp(argv[3],"-y")))// Checks whether the year tag was given
        {
            strcpy(tag_name,"TYER");
        }
         else if(!(strcmp(argv[3],"-A")))// Checks whether the album tag was given
        {
            strcpy(tag_name,"TALB");
        }
         else if(!(strcmp(argv[3],"-g")))// Checks whether the genre tag was given
        {
            strcpy(tag_name,"TCON");
        }  
         else if(!(strcmp(argv[3],"-c")))// Checks whether the comment tag was given
        {
            strcpy(tag_name,"COMM");
        } 
        else // Executes when the selected tag option is invalid
        {
            printf("Invalid tag\n");
            return;
        } 
        if(!(strcmp(tag_name,tag)))// Checks whether the tag_name is same as the tag in the mp3 file
        {
            found++;
            fwrite(tag,1,4,fp);// Writes the tag to the temporary file
            newsize=strlen(argv[4])+1 ;//find the size of new data + 1 byte for null character
            size=((newsize&0x000000FF)<<24)|((newsize&0x0000FF00)<<8)|((newsize&0x00FF0000)>>8)|((newsize&0xFF000000)>>24);//convert into big endian
            char new_data[newsize-1];// Allocates an array for the new data
            strcpy(new_data,argv[4]);
            fwrite(&size,1,4,fp);//write size into temporary file
            fwrite(flag,1,3,fp);//write flag into temporary file
            fwrite(new_data,1,newsize-1,fp);//write newsize bytes of data into temporary file

            break;// Stops searching after finding the requested tag,at a time only one information is to be edited
        }
        
        //execute when tag_name is not same as the tag in the mp3 file
        else{
            fwrite(tag,1,4,fp);// Copies the current tag to the temporary file
            fwrite(&size,1,4,fp);  // Copies the original size to the temporary file
            fwrite(flag,1,3,fp);  // Copies the original flags to the temporary file
            fwrite(data,1,newsize-1,fp);  // Copies the original data to the temporary file
             }
    }while(found!=1);
    int ch;

    while((ch=fgetc(fptr))!=EOF)// Reads the remaining bytes until the end of the file
    {
        fputc(ch,fp);// Copies each remaining byte into the temporary file
    }
    printf("Editing is done\n");
    fclose(fptr);// Closes the original file
    fclose(fp); // Closes the temporary file

}