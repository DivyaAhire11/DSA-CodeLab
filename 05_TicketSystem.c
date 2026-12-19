/* Develop a Customer Support Ticket System. Utilize a circular queue
implemented using arrays to handle incoming support requests. Each ticket
represents a customer support request, ensuring memory-efficient
management. Implement features for ticket submission, processing, and
displaying the current queue status */

#include <stdio.h>
#define MAX 5

typedef struct Ticket
{
    int id;
    char customerName[50];
    char issue[100];
} Ticket;

Ticket queue[MAX];
int front = -1, rear = -1;

void submitTicket()
{

    if ((rear + 1) % MAX == front)
    {
        printf("Ticket Queue is full. Cannot submit more tickets.\n");
        return;
    }

    Ticket newTicket;

    printf("Enter Ticket ID: ");
    scanf("%d", &newTicket.id);

    printf("Enter Customer Name: ");
    scanf("%s", newTicket.customerName);

    printf("Enter Issue Description: ");
    scanf("%s", newTicket.issue);

    if (front == -1)
        front = 0; // If queue was empty, set front to 0

    rear = (rear + 1) % MAX;
    queue[rear] = newTicket;

    printf("Ticket submitted successfully.\n");
}

void processTicket()
{
    if (front == -1)
    {
        printf("No Tickets to Process. Queue is empty.\n");
        return;
    }

    printf("\nProcessing Ticket ID : %d\n", queue[front].id);
    printf("Customer Name :%s\n", queue[front].customerName);
    printf("Issue Description :%s\n", queue[front].issue);

    if (front == rear)
    {
        front = rear = -1;
    }
    else
    {
        front = (front + 1) % MAX;
    }
    printf("--------Ticket Processed Successfully.--------\n");
}

void DisplayQueue()
{
    if (front == -1)
    {
        printf("No Tickets in Queue. Queue is empty.\n");
        return;
    }

    int i = front;
    printf("\n-----------Pending Tickets in Queue:----------\n");
    while (1)
    {
        printf("\nTicket ID : %d\n", queue[i].id);
        printf("Customer Name :%s\n", queue[i].customerName);
        printf("Issue Description :%s\n", queue[i].issue);
        printf("------------------------\n");

        if (i == rear)
            break;

        i = (i + 1) % MAX;
    }
}

int main(){
    int choice;

    do
    {
        printf("\n----------Customer Support Ticket System---------\n");
        printf("1. Submit a New Ticket(Enqueue)\n");
        printf("2. Process a ticket(Dequeue)\n");
        printf("3. Display All Pending Tickets\n");
        printf("4. Exit\n");

        printf("\nEnter your choice :");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            submitTicket(); // Call function to enqueue a ticket
            break;
        case 2:
            processTicket(); // Call function to dequeue a ticket
            break;
        case 3:
            DisplayQueue(); // Call function to display all tickets
            break;
        case 4:
            printf("Exiting the system. Goodbye!\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 4);
}
