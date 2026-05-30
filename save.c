#include "inverted.h"

void save_database(M_node *HT[])
{
    FILE *fptr = fopen("database.txt","w");

    if(fptr == NULL)
    {
        printf("\033[31mERROR: Database opening failed\033[0m\n");
        return;
    }

    printf("\033[36mSaving database to file...\033[0m\n");

    for(int i = 0; i < 27; i++)
    {
        if(HT[i] != NULL)
        {
            M_node *m_temp = HT[i];

            while(m_temp)
            {
                S_node *temp = m_temp->sub_link;

                while(temp)
                {
                    fprintf(fptr,"-> %d:: %s: %d :: %s :: %d|\n",
                            i,
                            m_temp->word,
                            m_temp->file_count,
                            temp->filename,
                            temp->word_count);

                    temp = temp->sub_link;
                }

                m_temp = m_temp->main_link;
            }
        }
    }

    fclose(fptr);

    printf("\033[32mDatabase saved successfully\033[0m\n");
}