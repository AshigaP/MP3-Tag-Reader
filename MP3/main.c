#include<stdio.h>
#include<string.h>
#include "view.h"
#include "edit.h"
#include "help.h"

int main(int argc,char *argv[])// Main function that receives command-line arguments
{
    if(argc<=1)// Checks whether the user has provided any command-line argument
    {
        printf("Invalid number of Arguments\n");
         printf("Please use \'./a.out -h\' to view the help menu.\n");
        return 0;// Terminates the program
    }
  char file_str[100];// Declares an array to store the MP3 file name
  if(!(strcmp(argv[1],"-v")))// Checks whether the user selected the view option
  {
    if(argc!=3)// Checks whether the correct number of arguments is provided
    {
        printf("Invalid number of Arguments\n");
        printf("Please use \'./a.out -h\' to view the help menu.\n");
        return 0;// Terminates the program
    }
    strcpy(file_str,argv[2]); // Copies the MP3 file name into file_str
    FILE *fptr=fopen(file_str,"r");// Opens the MP3 file in read mode
    if(fptr==NULL)// Checks whether the file was opened successfully
    {
        printf("file open failed\n");
        
        return 0;// Terminates the program
    }
    view(fptr);

  }
  else if(!(strcmp(argv[1],"-e"))) // Checks whether the user selected the edit option
  {
    if(argc!=5)// Checks whether the correct number of arguments is provided
    {
        printf("Invalid number of Arguments\n");
         printf("Please use \'./a.out -h\' to view the help menu.\n");
        return 0;// Terminates the program
    }
    strcpy(file_str,argv[2]);// Copies the MP3 file name into file_str
    FILE *fptr=fopen(file_str,"r");// Opens the MP3 file in read mode
    if(fptr==NULL)// Checks whether the file was opened successfully
    {
        printf("file open failed\n");
        return 0;// Terminates the program
    }
    edit(fptr,argv);// Calls the edit function to modify the MP3 tag
    remove(file_str); // Deletes the original MP3 file
    rename("temp.mp3",file_str);// Renames the temporary file to the original file name

  }
  else if(!(strcmp(argv[1],"-h")))// Checks whether the user selected the help option
  {
    if(argc!=2)// Checks whether the correct number of arguments is provided
    {
        printf("Invalid number of Arguments\n");
        printf("Please use \'./a.out -h\' to view the help menu.\n");
    }
    else
    help();// Calls the help function to display usage instructions
    return 0;// Terminates the program
   }
 else// Executes when the entered option is invalid
    {
        printf("Invalid number of Arguments\n");
         printf("Please use \'./a.out -h\' to view the help menu.\n");
        return 0;// Terminates the program
    }
}
 