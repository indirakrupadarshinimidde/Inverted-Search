#include "inverted.h"

void display_database(M_node *HT[])
{
printf("\033[90m+-----------------------------------------------------------+\n\033[0m");
printf("\033[36m|%-5s| %-10s | %-10s | %-11s | %-11s |\n\033[0m",
       "Index","Word", "File Num", "File Name", "Word Count");
printf("\033[90m+-----------------------------------------------------------+\n\033[0m");

for(int i = 0; i < 27; i++)
{
    if(HT[i] != NULL)
    {
        M_node *m_temp = HT[i];

        while(m_temp)
        {
            S_node *s_temp = m_temp->sub_link;

            while(s_temp)
            {
                if(s_temp == m_temp->sub_link)

                    printf("| \033[90m%-3d\033[0m | "
                           "\033[0m%-10s\033[0m | "
                           "\033[33m%-10d\033[0m | "
                           "\033[34m%-11s\033[0m | "
                           "\033[33m%-11d\033[0m |\n",
                           i,
                           m_temp->word,
                           m_temp->file_count,
                           s_temp->filename,
                           s_temp->word_count);

                else
                    printf("|     |            |            | "
                           "\033[34m%-11s\033[0m | "
                           "\033[33m%-11d\033[0m |\n",
                           s_temp->filename,
                           s_temp->word_count);

                s_temp = s_temp->sub_link;
            }

            m_temp = m_temp->main_link;
        }
    }
}

printf("\033[90m+-----------------------------------------------------------+\n\033[0m");
}