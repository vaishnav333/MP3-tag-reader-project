#include "types.h"
#include "header.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

Status read_and_validate_edit_arguments(int argc,char *argv[],View_Info *viewinfo)
{
    if(argc!=5)
    {
        printf("Not enough command line arguments.\n");
        return e_failure;
    }
    if(strlen(argv[2]) < 4)
    {
        printf("File name too short to be an mp3 file\n");
        return e_failure;
    }
    char *name = &argv[2][strlen(argv[2]) - 4];

    if(strcmp(name, ".mp3"))
    {
        printf("File is not mp3 format\n");
        return e_failure;
    }
    viewinfo->source_file_name=argv[2]; 
    
    viewinfo->fptr_source_file=fopen(argv[2],"rb");
    if(viewinfo->fptr_source_file==NULL)
    {
        printf("Opening mp3 file failed\n");
        return e_failure;
    }
    printf("Argument Validation successfull\n");
    return e_success;
}