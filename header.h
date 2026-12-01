#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>

typedef struct _ViewInfo
{
    char *source_file_name;
    FILE *fptr_source_file;
}View_Info;

typedef struct _EditInfo
{
    char *source_file_name;
}Edit_Info;

//check whether view or edit
OperationType CheckOperation(char *argv);

//validating arguments
Status read_and_validate_view_arguments(char *argv[],View_Info *viewinfo);

// checking header and verify version
Status check_header(View_Info *viewInfo);

// check for needed meta data
Status view_meta_data(View_Info *viewInfo);

// extract size as int from 4 bytes of file data
int extract_size_from_byte(const unsigned char *size_byte);

// printf the meta data
Status print_meta_data(View_Info *viewInfo,int size);

Status read_and_validate_edit_arguments(int argc,char *argv[],View_Info *viewinfo);


#endif