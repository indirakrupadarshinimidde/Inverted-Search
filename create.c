#include "inverted.h"
#include <stdio.h>
#include <ctype.h> 
#include <stdlib.h>
#include <string.h>

int create_database(M_node *HT[], F_node *head)
{
   F_node *temp = head;
      
   if (head == NULL)
   {
        printf("\033[36mINFO: No files to create database\033[0m\n");
        return FAILURE;
   }

   while(temp)
   {
        printf("\033[33mProcessing file: %s\033[0m\n", temp->f_name);
        load_data(temp->f_name, HT);
        temp = temp->link;
   }

   printf("\033[32mDatabase created successfully\033[0m\n");
   return SUCCESS;
}
   

// load_data
int load_data(char *f_name, M_node *HT[])
{
    char word[25];
    int ind;

    FILE *fptr = fopen(f_name, "r");
    if(fptr == NULL)
    {
        printf("\033[31mERROR: File could not open %s\033[0m\n", f_name);
        return FAILURE;
    }

    while(fscanf(fptr, "%s", word) != EOF)
    {
        for(int i = 0; word[i]; i++)
            word[i] = toupper(word[i]);

        int ind = get_index(word);

        M_node *m_temp = HT[ind];
        M_node *m_new = malloc(sizeof(M_node));

        strcpy(m_new->word, word);
        m_new->file_count = 1;
        m_new->main_link = NULL;
        m_new->sub_link = NULL;

        if(HT[ind] == NULL)
        {
            HT[ind] = m_new;

            S_node *sub = malloc(sizeof(S_node));
            strcpy(sub->filename, f_name);
            sub->word_count = 1;
            sub->sub_link = NULL;

            m_new->sub_link = sub;
        }
        else
        {
            M_node *prev = NULL;
            int word_found = 0;

            while(m_temp)
            {
                if(strcmp(m_temp->word, word) == 0)
                {
                    word_found = 1;
                    break;
                }
                prev = m_temp;
                m_temp = m_temp->main_link;
            }

            if(word_found)
            {
                S_node *s_temp = m_temp->sub_link;
                S_node *s_prev = NULL;
                int file_found = 0;

                while(s_temp != NULL)
                {
                    if(strcmp(s_temp->filename, f_name) == 0)
                    {
                        s_temp->word_count++;
                        file_found = 1;
                        break;
                    }
                    s_prev = s_temp;
                    s_temp = s_temp->sub_link;
                }

                if(!file_found)
                {
                    S_node *new_s = malloc(sizeof(S_node));
                    strcpy(new_s->filename, f_name);
                    new_s->word_count = 1;
                    new_s->sub_link = NULL;

                    new_s->sub_link = m_temp->sub_link;
                    m_temp->sub_link = new_s;
                    m_temp->file_count++;
                }

                free(m_new);
            }
            else
            {
                prev->main_link = m_new;

                S_node *sub = malloc(sizeof(S_node));
                strcpy(sub->filename, f_name);
                sub->word_count = 1;
                sub->sub_link = NULL;

                m_new->sub_link = sub;
            }
        }
    }

    fclose(fptr);
    return SUCCESS;
}


// get index
int get_index(char *word)
{
    char ch = word[0];

    if(isalpha(ch))
        return toupper(ch) - 'A';
    else
        return 26;
}