#include<stdio.h>
#include<string.h>
#include"types.h"
#include"header.h"


int main(int argc,char *argv[])
{
    View_Info viewInfo;
    Edit_Info editInfo;

    if(argc<2)
    {
        printf("Not enough command line arguments\n");
        return 0;
    }
    
    OperationType operation=CheckOperation(argv[1]);
    if(operation==e_unsupported)
    {
        printf("Inavlid command line argument!!\n");
        return 0;
    }
    else if(operation==e_view)
    {
        if(read_and_validate_view_arguments(argv,&viewInfo)==e_failure)
        {
            printf("Validation of arguments failed..\n");
            return 0;
        }
        printf("Read and validation successfull\n");

        if(check_header(&viewInfo)==e_failure)
        {
            return 0;
        }
        if(view_meta_data(&viewInfo)==e_failure)
        {
            printf("Viewing failed\n");
            return 0;
        }
    }
    else
    {
        if(read_and_validate_edit_arguments(argc,argv,&editInfo)==e_failure)
        {
            printf("Validation of arguments failed..\n");
            return 0;
        }
        printf("Edit\n");
    }
}

OperationType CheckOperation(char *op)
{
    if(strlen(op)!=2)
    return e_unsupported;

    if(op[1]=='v')
    return e_view;

    else if(op[1]=='e')
    return e_edit;

    return e_unsupported;
}


