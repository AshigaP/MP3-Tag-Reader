#include <stdio.h>

void help()
{
    printf("\n");
    printf("====================================================\n");
    printf("               MP3 TAG READER HELP MENU                     \n");
    printf("====================================================\n");

    printf("\n[ VIEW MODE ]\n");
    printf("----------------------------------------------------\n");
    printf("  View MP3 information\n");
    printf("  Usage : ./a.out -v <file_name>\n");
    printf("----------------------------------------------------\n");

    printf("[ EDIT MODE ]\n");
    printf("----------------------------------------------------\n");
    printf("  Edit MP3 tag information\n");
    printf("  Usage : ./a.out -e <file_name> <option> \"<new_value>\"\n");
    printf("----------------------------------------------------\n");

    printf("\n  Available options:\n");
    printf("      -t    Title\n");
    printf("      -a    Artist\n");
    printf("      -y    Year\n");
    printf("      -A    Album\n");
    printf("      -g    Genre\n");
    printf("      -c    Comment\n");

    printf("\n----------------------------------------------------\n");
    printf("  Example:\n");
    printf("      ./a.out -e sample.mp3 -t \"New Song\"\n");
    printf("----------------------------------------------------\n");

    printf("\n");
}