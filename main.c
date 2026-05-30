#include "inverted.h"

int main(int argc, char *argv[])
{
    F_node *head = NULL;
    M_node *HT[27] ={0};
     
	 if(argc < 2)
    {
        printf("\033[31mINFO: Please pass the file names\n\033[0m");
        return FAILURE;
    }

	int i = 1, ret1, ret2;
	int ret;

	while( i < argc )
	{
		ret = validate_files(argv[i], &head);
		if(ret == SUCCESS)
		{
		    ret2 =  check_duplicates(head, argv[i]);
		}
		else
		{
              return FAILURE;
		}
		i++;
	}

    int option;
    do
    {
		printf("\n\033[35m===== DATABASE MENU =====\033[0m\n");
	printf("\033[34mSelect your choice among following operations:\033[0m\n");
	printf("1. Create Database\n2. Display Database\n3. Save Database\n4. Search\n5. Update Database\n6. Exit\n\n");

	printf("\033[32mEnter your choice : \033[0m");

	scanf("%d", &option);

	switch (option)
	{
	    case 1:
		create_database(HT, head);
		break;

	    case 2:
		display_database(HT);
		break;

	    case 3:
		save_database(HT);
		    break;

	    case 4:
		search_database(HT);
		break;

	    case 5:
		update_database(HT, &head);
		break;

	    case 6:
		   printf("\033[32mExiting from database\n\033[0m");
		break;

	    default:
		printf("\033[31mINFO : Please enter the valid option\n\033[0m");
	}
    }while( option != 6 );

    return 0;
}