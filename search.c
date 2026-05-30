#include "inverted.h"
#include <string.h>
#include <ctype.h>

void search_database(M_node *HT[])
{
    char word[30];
    int index;

    printf("\033[36mEnter the word which you want to search: \033[0m");
    scanf("%s", word);

    if(word[0] >= 'A' && word[0] <= 'Z')
        index = word[0] - 'A';
    else if(word[0] >= 'a' && word[0] <= 'z')
        index = word[0] - 'a';
    else
        index = 26;

    if(HT[index] == NULL)
    {
        printf("\033[31mWord not found in database!\033[0m\n");
        return;
    }

    M_node *m_temp = HT[index];

    while(m_temp)
    {
        if(strcmp(word, m_temp->word) == 0)
        {
            printf("\033[32mWord \"%s\" found\033[0m\n", word);
            printf("\033[35mFile count: %d\033[0m\n", m_temp->file_count);

            S_node *sub = m_temp->sub_link;

            while(sub)
            {
                printf("\033[33mFile: %s  |  Word count: %d\033[0m\n",
                       sub->filename, sub->word_count);

                sub = sub->sub_link;
            }
            return;
        }

        m_temp = m_temp->main_link;
    }

    printf("\033[31mWord not found in database!\033[0m\n");
}