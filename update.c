#include "inverted.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int update_database(M_node *HT[], F_node **head)
{
    char file_name[50];

    printf("\033[36mEnter the new file name: \033[0m");
    scanf("%s", file_name);

    int ret = validate_files(file_name, head);
    if (ret == FAILURE)
    {
        printf("\033[31mINFO: File validation failed\033[0m\n");
        return FAILURE;
    }

    int dup = check_duplicates(*head, file_name);
    if (dup == FAILURE)
    {
        printf("\033[33mDuplicate file %s is ignored\033[0m\n", file_name);
        return FAILURE;
    }

    insert_last(head, file_name);

    if (load_data(file_name, HT) == SUCCESS)
    {
        printf("\033[32mDatabase updated successfully with file: %s\033[0m\n", file_name);
        return SUCCESS;
    }
    else
    {
        printf("\033[31mFailed to update database\033[0m\n");
        return FAILURE;
    }
}