#include "inverted.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function definitions */

int validate_files(char *file_name, F_node **head)
{
    if(check_duplicates(*head, file_name) == FAILURE)
    {
        FILE *fptr = fopen(file_name, "r");

        if(fptr != NULL)
        {
            fseek(fptr, 0, SEEK_END);
            long int position = ftell(fptr);

            printf("\033[36mFile size: %ld bytes\033[0m\n", position);

            if(position == 0)
            {
                printf("\033[31mTask failed: File is empty\033[0m\n");
                return FAILURE;
            }
            else
            {
                rewind(fptr);
            }

            insert_last(head, file_name);
            fclose(fptr);
        }
        else
        {
            printf("\033[31mFile %s not found\033[0m\n", file_name);
            return FAILURE;
        }
    }
    else
    {
        printf("\033[33mDuplicate file %s is ignored\033[0m\n", file_name);
    }

    return SUCCESS;
}

int insert_last(F_node **head, char *f_name)
{
    F_node *new = malloc(sizeof(F_node));

    if(!new)
    {
        printf("\033[31mMemory allocation failed\033[0m\n");
        return FAILURE;
    }

    strcpy(new->f_name, f_name);
    new->link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    F_node *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}

int check_duplicates(F_node *head, char *f_name)
{
    F_node *temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->f_name, f_name) == 0)
        {
            return SUCCESS;
        }

        temp = temp->link;
    }

    return FAILURE;
}

int print_filenames(F_node *head)
{
    if(head == NULL)
    {
        printf("\033[31mNo files available\033[0m\n");
        return FAILURE;
    }

    printf("\033[36mFiles in database:\033[0m\n");

    F_node *temp = head;

    while(temp != NULL)
    {
        printf("\033[32m%s\033[0m\n", temp->f_name);
        temp = temp->link;
    }

    return SUCCESS;
}