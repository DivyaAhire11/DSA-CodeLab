/* Implement a Car Management System using Doubly Linked List which will
maintain a list of car models, their price, name of the manufacture, engine
capacity etc. as a doubly linked list. The menu should make provisions for
inserting information pertaining to new car models, delete obsolete models,
update data such as price besides answering queries such as listing all car
models within a price range specified by the client and listing all details
given a car model */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Car
{
    int id;
    char carModel[50];
    char manufacturer[50];
    float price;
    int engineCapacity;
    struct Car *next, *prev;
} Car;

Car *head = NULL;
int cnt = 0;

void addCar()
{
    Car *newCar = (Car *)malloc(sizeof(Car));

    if (newCar == NULL)
    {
        printf("memory allocation failed!\n");
        return;
    }

    printf("Enter Car id : ");
    scanf("%d", &newCar->id);

    printf("Enter Car Model : ");
    scanf("%s", newCar->carModel);

    printf("Enter Manufacturer : ");
    scanf("%s", newCar->manufacturer);

    printf("Enter Price : ");
    scanf("%f", &newCar->price);

    printf("Enter Engine Capacity : ");
    scanf("%d", &newCar->engineCapacity);

    newCar->next = NULL;
    newCar->prev = NULL;

    if (head == NULL)
    {
        head = newCar;
    }
    else
    {
        Car *temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newCar;
        newCar->prev = temp;
    }

    cnt++;
    printf("Car added successfully!\n");
}

void removeCar()
{
    char carModel[50];
    if (head == NULL)
    {
        printf("LIST IS EMPTY\n");
        return;
    }
    printf("\n Enter Car Model to remove : ");
    scanf("%s", carModel);

    Car *temp = head;

    while (temp != NULL)
    {
        if (strcmp(temp->carModel, carModel) == 0)
        {

            if (temp->prev == NULL)
                head = temp->next; // first node is to be deleted
            else
                temp->prev->next = temp->next;

            if (temp->next != NULL)
                temp->next->prev = temp->prev;

            free(temp);
            cnt--;
            printf("Car removed successfully!\n");
            return;
        }

        temp = temp->next;
    }
    printf("\n**Car not found.**\n");
}

void displayCars()
{
    Car *temp = head;
    if (temp == NULL)
    {
        printf("\nNo Cars available.\n");
        return;
    }
    printf("\nCar ID\tCar Model\tManufacturer\tPrice\tEngine Capacity\n");
    while (temp != NULL)
    {
        printf("%d\t%s\t%s\t%.2f\t%d\n", temp->id, temp->carModel, temp->manufacturer, temp->price, temp->engineCapacity);
        temp = temp->next;
    }
}

void searchCar()
{
    char carModel[50];
    if (head == NULL)
    {
        printf("LIST IS EMPTY\n");
        return;
    }
    printf("Enter Car Model to search : ");
    scanf("%s", carModel);

    Car *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->carModel, carModel) == 0)
        {
            printf("\nCar found:\n ID: %d, \n Car Model: %s, \n Manufacturer: %s\n Price: %.2f \n Engine Capacity: %d", temp->id, temp->carModel, temp->manufacturer, temp->price, temp->engineCapacity);
            return;
        }
        temp = temp->next;
    }
    printf("\n**Car not found.**\n");
}

void updateCarPrice()
{
    int id;
    if (head == NULL)
    {
        printf("LIST IS EMPTY\n");
        return;
    }
    printf("Enter Car ID to Update Price :");
    scanf("%d", &id);

    Car *temp = head;
    while (temp != NULL)
    {
        if (temp->id == id)
        {
            printf("Enter New Price :");
            scanf("%f", &temp->price);
            printf("Price Updated Successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Car not found.\n");
}

void priceRangeQuery()
{
    float minPrice, maxPrice;
    printf("Enter Minimum Price :");
    scanf("%f", &minPrice);
    printf("Enter Maximun Price :");
    scanf("%f", &maxPrice);

    Car *temp = head;
    while (temp != NULL)
    {
        if (temp->price >= minPrice && temp->price <= maxPrice)
        {
            printf("\nCar Found:\n ID : %d,\n Car Model : %s,\n Manufacturer : %s,\n Price : %.2f,\n Engine Capacity : %d\n", temp->id, temp->carModel, temp->manufacturer, temp->price, temp->engineCapacity);
        }

        temp = temp->next;
    }
}
int main()
{
    int choice;
    do
    {
        printf("\n----------Car Management System---------\n");
        printf("1. Insert New Car Model\n");
        printf("2. Delete Obsolete Car Models\n");
        printf("3. Display All Cars\n");
        printf("4. Update Car Price\n");
        printf("5. Search Cars by Model\n");
        printf("6. Display Cars Within Price Range\n");
        printf("7. Exit\n");

        printf("\nEnter your choice :");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addCar();
            break;
        case 2:
            removeCar();
            break;
        case 3:
            displayCars();
            break;
        case 4:
            updateCarPrice();
            break;
        case 5:
            searchCar();
            break;
        case 6:
            priceRangeQuery();
            break;
        case 7:
            printf("Exiting the program.\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);
    return 0;
}
