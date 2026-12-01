#include "types.h"
#include "header.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>



Status read_and_validate_view_arguments(char *argv[],View_Info *viewinfo)
{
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

Status check_header(View_Info *viewInfo)
{
        unsigned char tag[4]; //one byte for null
        if(fread(tag,3,1,viewInfo->fptr_source_file)!=1)
        {
            printf("Reading tag failed\n");
            return e_failure;
        }
        tag[3]='\0';

        if(strcmp(tag,"ID3")!=0)
        {
            printf("ID3 tag not found\n");
            return e_failure;
        }

        unsigned char bal_header[7];
        if(fread(header,7,1,viewInfo->fptr_source_file)!=1)
        {
            printf("Reading header failed\n");
            return e_failure;
        }

        if(bal_header[0]!=3||bal_header[0]!=4)
        {
            printf("Unmatched version\n");
            return e_failure;
        }
        if(bal_header[1]!=0)
        {
            printf("Unmatched version\n");
            return e_failure;
        }
}

Status view_meta_data(View_Info *viewInfo)
{
    int count=6;
    while(count)
    {
       
        unsigned char meta_data_tag[4];
        if(fread(meta_data_tag,4,1,viewInfo->fptr_source_file)!=1)
            {
                printf("Reading meta data tag failed\n");
                return e_failure;
            }

        const unsigned char size_byte[4];
        int size;
        if(fread(size_byte,4,1,viewInfo->fptr_source_file)!=1)
            {
                printf("Reading meta data size failed\n");
                return e_failure;
            }    
        size=extract_size_from_byte(size_byte);

        fseek(viewInfo->fptr_source_file,3,SEEK_CUR);

        if(strcmp(meta_data_tag,"TPE1")==0)
        {
            count--;
            printf("Artist name : ");
            print_meta_data(viewInfo,size);

        }
        else if(strcmp(meta_data_tag,"TIT2")==0)
        {
            count--;
            printf("Song name/Title : ");
            print_meta_data(viewInfo,size);
        }
        else if(strcmp(meta_data_tag,"TALB")==0)
        {
            count--;
            printf("Album : ");
            print_meta_data(viewInfo,size);
        }
        else if(strcmp(meta_data_tag,"TYER")==0)
        {
            count--;
            printf("Year : ");
            print_meta_data(viewInfo,size);
        }
        else if(strcmp(meta_data_tag,"TCON")==0)
        {
            count--;
            printf("Content type : ");
            print_meta_data(viewInfo,size);
        }
        else if(strcmp(meta_data_tag,"COMM")==0)
        {
            count--;
            printf("Composer : ");
            print_meta_data(viewInfo,size);
        }
        else
        {
            fseek(viewInfo->fptr_source_file,size,SEEK_CUR);
        }
        
    }
}

int extract_size_from_byte(const unsigned char *size_byte)
{
    
    unsigned int size=(size_byte[3]<<24) 
                    || (size_byte[2]<<16) 
                    || (size_byte[1]<<8) 
                    || (size_byte[0]);
    return size;
}

Status print_meta_data(View_Info *viewInfo,int size)
{
    unsigned char data[size+1];
    if(fread(data,size,1,viewInfo->fptr_source_file)!=1)
    {
        printf("Reading data failed\n");
        return e_failure;
    }
    data[size]='\0';

    printf("%s\n",data);
}






