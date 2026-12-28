#ifndef CONTACT_H
#define CONTACT_H

#include<stdio.h>
#include<string.h>

struct Contact
{
    char name[50];
    char phone[15];
    char email[50];
};

struct AddressBook
{
    struct Contact contacts[100];
    int Contactcount;
    int index_record[100];
};

//Functions prototypes for all functions
void pull_file_data(struct AddressBook *, char *);
void push_data_to_file(struct AddressBook *, char *);
void add_contact(struct AddressBook *);
void search_contact(struct AddressBook *);
void edit_contact(struct AddressBook *);
void delete_contact(struct AddressBook *);
void list_contact(struct AddressBook *);
int mobile_verify(char []);
int gmail_verify(struct AddressBook *, char []);
void search_by_name(struct AddressBook *,char []);
void search_by_phone(struct AddressBook *,char []);
void search_by_gmail(struct AddressBook *,char []);

#endif
