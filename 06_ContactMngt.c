/* Implement a Contact Management System using Binary Search Tree (BST)
with insert, delete, search, and traversal. Extend with balancing concept
discussion */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contact
{
    char name[50];
    char phone[15];
    struct Contact *left, *right;
} Contact;

Contact *createNode(char name[], char phone[])
{
    Contact *newNode = (Contact *)malloc(sizeof(Contact));
    strcpy(newNode->name, name);
    strcpy(newNode->phone, phone);
    newNode->left = newNode->right = NULL;
    return newNode;
}

Contact *insert(Contact *root, char name[], char phone[])
{
    if (root == NULL)
      return createNode(name, phone);
    
    if (strcmp(name, root->name) < 0)
        root->left = insert(root->left, name, phone);
    else if (strcmp(name, root->name) > 0)
        root->right = insert(root->right, name, phone);
    else
        printf("Duplicate contact ignored\n");
    return root;
}

void searchContact(Contact *root, char name[])
{
    if (root == NULL)
    {
        printf("Contact Not Found\n");
        return;
    }
    if (strcmp(name, root->name) == 0) {
        printf("\nContact Found!\n");
        printf("Name  : %s\n", root->name);
        printf("Phone : %s\n", root->phone);
    }
    else if (strcmp(name, root->name) < 0)
        searchContact(root->left, name);
    else
        searchContact(root->right, name);
}
//find minimum node(used in delete)
Contact *minNode(Contact *root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

//   3 Deletion Cases
//Node with no children
//Node with one child
//Node with two children

Contact *deleteContact(Contact *root, char name[])
{
    if (root == NULL)
       return NULL;
    
    if (strcmp(name, root->name) < 0)
      root->left = deleteContact(root->left, name);
    else if (strcmp(name, root->name) > 0)
     root->right = deleteContact(root->right, name);
    
    else
    {
        Contact *temp;
        if (root->left == NULL)   //Node with Right Child
        {
            temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)   //Node with Left Child
        {
            temp = root->left;
            free(root);
            return temp;
        }
        //Node with 2 Childs
        temp = minNode(root->right);     //Find the smallest node in the right subtree
        strcpy(root->name, temp->name);   //copy it name and phone number to root node
        strcpy(root->phone, temp->phone);
        root->right = deleteContact(root->right, temp->name);  //Delete the Original Node
    }
    return root;  // deleted nodes child with its parent
}
//Display Contacts(Inorder)
void displayContact(Contact *root)
{
    if (root != NULL)
    {
        displayContact(root->left);
        printf("%s - %s\n", root->name, root->phone);
        displayContact(root->right);
    }
}
int main()
{
    Contact *root = NULL;
    int choice;
    char name[50], phone[15];

    do
    {
        printf("\n------- Contact Management System (BST) -------\n");
        printf("1. Add a New Contact\n");
        printf("2. Delete a Contact\n");
        printf("3. Search for a Contact\n");
        printf("4. Display All Contacts\n");
        printf("5. Exit\n");

        printf("\nEnter your choice :");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter Name : ");
            scanf("%s", name);
            printf("Enter Phone:");
            scanf("%s", phone);

            root = insert(root, name, phone);
            printf("------Contact Added Successfulyy!-------\n");
            break;
        case 2:
            printf("Enter Name of Node to be delete : ");
            scanf("%s", name);
            root = deleteContact(root, name);
            break;
        case 3:
            printf("Enter Name for Search: ");
            scanf("%s", name);
            searchContact(root, name);
            break;
        case 4:
            printf("\n------Contact List DISPLAY------\n");
            displayContact(root);
            break;
        case 5:
            printf("Exiting....\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
        }
    } while (choice != 5);
    return 0;
}