#include"addressbook.h"
int s_no = 0;
int search_flag = 0;

void pull_file_data(struct AddressBook *addressbook, char *file){
    FILE *fp = fopen(file, "r");

    if (fp == NULL) {
        printf("No file found\n");
        return;

    }

    while(fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressbook->contacts[addressbook->Contactcount].name,
                         addressbook->contacts[addressbook->Contactcount].phone,
                         addressbook->contacts[addressbook->Contactcount].email)==3){
        addressbook->Contactcount++;
    }
    fclose(fp);
}

void add_contact(struct AddressBook *addressbook)
{
    char temp_name[50];
    char mobile[20];
    char gmail[50];
    printf("Enter the name: ");
    scanf(" %[^\n]",temp_name);

    label1: printf("Enter the Mobile No.: ");
    scanf("%s",mobile);
    
    while (mobile_verify(mobile)==0){
        printf("Invalid Mobile Number\n");
        printf("Please enter valid mobile No.: \n");
        goto label1;
    }

    label2: printf("Enter the mail id: ");
    scanf("%s",gmail);

    if (gmail_verify(addressbook,gmail)==-1){
        printf("Gmail Already exists\n");
        printf("Please enter another mail id: \n");
        goto label2;
    }

  while (gmail_verify(addressbook,gmail)==0){
    printf("Invaild Mail Id\n");
    printf("Please enter valid mail id: \n");
    goto label2;
  }  

  if (mobile_verify(mobile) && gmail_verify(addressbook,gmail)){
    strcpy(addressbook->contacts[addressbook->Contactcount].name,temp_name);
    strcpy(addressbook->contacts[addressbook->Contactcount].phone,mobile);
    strcpy(addressbook->contacts[addressbook->Contactcount].email,gmail);

    addressbook->Contactcount++;
  }
    
}

int mobile_verify(char mobile[])
{
    int i;
    for (i=0;mobile[i]!='\0';i++){
        if (mobile[i]<'0' || mobile[i]>'9')
        return 0;
    }
    if (mobile[0]<'6'||mobile[0]>'9')
        return 0;

    return 1;    
}

int gmail_verify(struct AddressBook *addressbook, char gmail[])
{
    int l = strlen(gmail);

    if (l<=10)
       return 0;

    for (int i=0;i<addressbook->Contactcount;i++){
        if (strcmp(addressbook->contacts[i].email,gmail)==0){
            return -1;
        }

    }  

    if (strcmp(gmail+l-10,"@gmail.com")==0)
       return 1;  
}

void list_contact(struct AddressBook *addressbook)
{
    if ((addressbook->Contactcount)==0)
        printf("No data found\nPlease Enter Data\n");

    for (int i = 0; i < (addressbook->Contactcount); i++)
    {
        printf("Name: %s, ", addressbook->contacts[i].name);
        printf("Phone: %s, ", addressbook->contacts[i].phone);
        printf("Email: %s, ", addressbook->contacts[i].email);
        printf("\n");
    }
}

void search_contact(struct AddressBook *addressbook)
{
    int choice;
    printf("Search by below options:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("3. Email\n");
    printf("Enter your option: ");
    scanf("%d", &choice);

    switch(choice){

        case 1:
               char Name[50];
               printf("Enter the Name to search: ");
               scanf(" %[^\n]",Name);
               search_by_name(addressbook,Name);
               break;

        case 2:
               char Mobile[20];
               printf("Enter the Phone No. to search: ");
               scanf("%s",Mobile);
               search_by_phone(addressbook,Mobile);
               break;

        case 3:
               char Gmail[50];
               printf("Enter the gmail to search: ");
               scanf("%s",Gmail);
               search_by_gmail(addressbook,Gmail);
               break;

        default:
                printf("Invalid option\nPlease choose correct option\n");       
    }
}

void search_by_name(struct AddressBook *addressbook,char Name[])
{
    s_no = 1;
    for (int i=0;i<(addressbook->Contactcount);i++){
        if (strcmp(addressbook->contacts[i].name,Name)==0){
            printf("%d",s_no);
            printf("%s",addressbook->contacts[i].name);
            printf("%s",addressbook->contacts[i].phone);
            printf("%s\n",addressbook->contacts[i].email);
            s_no++;
            addressbook->index_record[i]=1;
        }
    }
    if (s_no == 1)
       printf("Contact Not Found\n");

    if (search_flag == 0){
        for (int i=0;i<100;i++)
           addressbook->index_record[i] = 0;
    }   
    
}

void search_by_phone(struct AddressBook *addressbook, char Mobile[])
{
        s_no = 1;
    for (int i=0;i<(addressbook->Contactcount);i++){
        if (strcmp(addressbook->contacts[i].phone,Mobile)==0){
            printf("%d",s_no);
            printf("%s",addressbook->contacts[i].name);
            printf("%s",addressbook->contacts[i].phone);
            printf("%s\n",addressbook->contacts[i].email);
            s_no++;
            addressbook->index_record[i]=1;
        }
    }
    if (s_no == 1)
       printf("Contact Not Found\n");

    if (search_flag == 0){
        for (int i=0;i<100;i++)
           addressbook->index_record[i] = 0;
    } 

}

void search_by_gmail(struct AddressBook *addressbook,char Gmail[])
{
        s_no = 1;
    for (int i=0;i<(addressbook->Contactcount);i++){
        if (strcmp(addressbook->contacts[i].email,Gmail)==0){
            printf("%d",s_no);
            printf("%s",addressbook->contacts[i].name);
            printf("%s",addressbook->contacts[i].phone);
            printf("%s\n",addressbook->contacts[i].email);
            s_no++;
            addressbook->index_record[i]=1;
        }
    }
    if (s_no == 1)
       printf("Contact Not Found\n");

    if (search_flag == 0){
        for (int i=0;i<100;i++)
           addressbook->index_record[i] = 0;
    } 
}

void delete_contact(struct AddressBook *addressbook)
{
    if (addressbook->Contactcount==0){
        printf("No data found\nPlease Enter Data\n");
    }
    else{
    search_flag = 1;
    search_contact(addressbook);

    int delete_index, delete_count=0,choice_delete;
    char opt;
    label2:printf("Enter the S.No. of the contact to delete: ");
    scanf("%d",&choice_delete);

    if (choice_delete>=s_no || choice_delete<=0){
        printf("Invalid S.No.\nPlease enter valid S.No. to delete: \n");
        goto label2;
    }
    
    for (int i=0;i<addressbook->Contactcount;i++){
        if (addressbook->index_record[i]==1){
            delete_count++;

        if (choice_delete==delete_count){
            delete_index = i;
            break;
            } 
        }
    } 
    printf("Are you sure you want to delete this contact?\n");
    printf("Yes or NO (y/n):");
    scanf(" %c",&opt);

    if (opt == 'y' || opt == 'Y'){
                    
        for (int j=delete_index;j<(addressbook->Contactcount)-1;j++){
            addressbook->contacts[j] = addressbook->contacts[j+1];
            }
                addressbook->Contactcount--;
                printf("Contact Deleted Successfully\n");
            }
    search_flag = 0;
        for (int i=0;i<100;i++)
              addressbook->index_record[i] = 0;        

            }
        }

void edit_contact(struct AddressBook *addressbook)
{
    search_flag = 1;
    int edit_index, edit_option, edit_count=0;
    search_contact(addressbook);
    label3: printf("Enter the S.No to edit the contact: ");
    scanf(" %d",&edit_option);
     if (edit_option>=s_no){
        printf("Invalid Option\nPlease choose correct No.");
        goto label3;
     }
     for (int i=0;i<addressbook->Contactcount;i++){
        if (addressbook->index_record[i]==1)
           edit_count++;
        if (edit_count==edit_option){
            edit_index=i;
            break;
        }   
     }
     char new_name[50];
     char new_mobile[20];
     char new_gmail[50];
     int edit_choice;

    do{
        printf("Choose the option to edit:\n");
        printf("1.Edit Name: \n");
        printf("2.Edit Phone No.\n");
        printf("3.Edit email id:\n");
        printf("4.Exit\n");
        printf("Enter the option: ");
        scanf("%d",&edit_choice);

        switch(edit_choice){
            case 1: 
                    printf("Enter the New Name: ");
                    scanf(" %[^\n]",new_name);
                    strcpy(addressbook->contacts[edit_index].name,new_name);
            break;

            case 2: 
                    label4:printf("Enter the New Phone No.: ");
                    scanf("%s",new_mobile);
                    if (mobile_verify(new_mobile)==0){
                        printf("Invalid Mobile Number\n");
                        printf("Please enter valid mobile No.: \n");
                        goto label4;
                        break;
                    }
                    strcpy(addressbook->contacts[edit_index].phone,new_mobile);
            break;
            
            case 3: 
                    label5: printf("Enter the new email id: ");
                    scanf("%s",new_gmail);
                    if (gmail_verify(addressbook,new_gmail)==0){
                        printf("Invalid Email ID\n");
                        printf("Please enter valid email id: \n");
                        goto label5;
                    }

                    if (gmail_verify(addressbook,new_gmail)==-1){
                        printf("Gmail Already exists\n");
                        printf("Please enter another mail id: \n");    
                        goto label5;
                    }
                    strcpy(addressbook->contacts[edit_index].email,new_gmail);
            break;

            case 4: 
                    printf("Editing... Completed\nExiting.....");
            break;
            
            default: printf("Entered Invaild Option\nPlease choose correct option...");

    }
    
    }while(edit_choice!=4);
}

void push_data_to_file(struct AddressBook *addressbook, char *file)
{
    FILE *fp = fopen(file, "w");
    for (int i=0;i<addressbook->Contactcount;i++){
        fprintf(fp,"%s,%s,%s\n",addressbook->contacts[i].name,
                                addressbook->contacts[i].phone,
                                addressbook->contacts[i].email);
    }
    fclose(fp);
}   
