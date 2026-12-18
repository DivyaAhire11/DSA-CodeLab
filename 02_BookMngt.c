/* Write a menu-driven Book Management System that utilizes a singly linked
list to handle operations such as adding, removing, and displaying books, as
well as searching for specific books and counting the total number of books
available */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book
{
    int id;
    char title[50];
    char author[50];
    struct Book *next;
} Book;

Book *head = NULL;
int cnt = 0;

void addBook()
{
    Book *newBook = (Book *)malloc(sizeof(Book));

    if (newBook == NULL)
    {
        printf("memory allocation failed!\n");
        return;
    }

    printf("Enter book id : ");
    scanf("%d", &newBook->id);

    printf("Enter book Name : ");
    scanf("%s", newBook->title);

    printf("Enter book Author : ");
    scanf("%s", newBook->author);

    newBook->next = NULL;

    if (head == NULL)
    {
        head = newBook;
    }
    else
    {
        Book *temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newBook;
    }

    cnt++;
    printf("Book added successfully!\n");
}

void removeBook()
{
    char title[50];
    if (head == NULL)
    {
        printf("LIST IS EMPTY\n");
        return;
    }
    printf("\n Enter book Name to remove : ");
    scanf("%s", title);

    Book *temp = head;
    Book *prev = NULL;

    while (temp != NULL)
    {
        if (strcmp(temp->title, title) == 0)
        {

            if (prev == NULL)
                head = temp->next; // first node is to be deleted
            else
                prev->next = temp->next;

            free(temp);
            cnt--;
            printf("Book removed successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("\n**Book not found.**\n");
}
void displayBooks()
{
    Book *temp = head;
    if (temp == NULL)
    {
        printf("\nNo books available.\n");
        return;
    }
    printf("\nBook ID\tTitle\tAuthor\n");
    while (temp != NULL)
    {
        printf("%d\t%s\t%s\n", temp->id, temp->title, temp->author);
        temp = temp->next;
    }
}
void searchBook()
{
    char title[50];
    printf("Enter book Name to search : ");
    scanf("%s", title);

    if (head == NULL)
    {
        printf("LIST IS EMPTY\n");
        return;
    }
    Book *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->title, title) == 0)
        {
            printf("\nBook found:\n ID: %d, \n Title: %s, \n Author: %s\n", temp->id, temp->title, temp->author);
            return;
        }
        temp = temp->next;
    }
    printf("\n**Book not found.**\n");
}
void countBooks()
{
    printf("Total number of Books : %d\n", cnt);
}
void main()
{
    int choice;
    do
    {
        printf("\n----------Book Management System---------\n");
        printf("1. Add Book\n");
        printf("2. Remove Book\n");
        printf("3. Display Books\n");
        printf("4. Search Specific Book\n");
        printf("5. Count Total Books\n");
        printf("6. Exit\n");

        printf("\nEnter your choice :");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addBook();
            break;
        case 2:
            removeBook();
            break;
        case 3:
            displayBooks();
            break;
        case 4:
            searchBook();
            break;
        case 5:
            countBooks();
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);
}
