#include"addressbook.h"

int main(){

 struct AddressBook addressbook;
for (int i=0;i<100;i++)
   addressbook.index_record[i] = 0;

 addressbook.Contactcount = 0;

 pull_file_data(&addressbook, "database.csv");
 int option;

 do {

    printf("Address Book Menu:\n");
    printf("1. Add Contact\n");
    printf("2. Search Contact\n");
    printf("3. Edit Contact\n");
    printf("4. Delete Contact\n");
    printf("5. List all Contacts\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &option);

    switch (option) {
        case 1:
            add_contact(&addressbook);
            break;
        case 2:
            search_contact(&addressbook);
            break;
        case 3:
            edit_contact(&addressbook);
            break;
        case 4:
            delete_contact(&addressbook);
            break;
        case 5:
            list_contact(&addressbook);
            break;
        case 6:
            push_data_to_file(&addressbook, "database.csv");
            printf("Saving and Exiting...\n");
            break;
        default:
            printf("Invalid option. Please try again.\n");
    }

 }while(option !=6 );

    return 0;
}	
