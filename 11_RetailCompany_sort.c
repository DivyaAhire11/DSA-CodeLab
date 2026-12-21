/* Write a program to sort a list of sales data for a retail company. Each record
represents sales and contains the following information: sales ID, customer
name, product name, quantity sold, and total sale amount. sort the sales data
based on the total sale amount in descending order using the Merge Sort
algorithm. / Quick sort method */

#include <stdio.h>

struct Sales
{
    int id;
    char customer[30];
    char product[30];
    int quantity;
    float amount;
};

void merge(struct Sales s[], int low, int mid, int high)
{
     struct Sales temp[20];
     int i = low, j = mid+1, k = low; // i = left part , j= right part , k = position where we insert the larger amount

     while(i <= mid && j <= high){ // left part = 90,000 45,000  , right part = 70,000 , 25,000, 12,000
        if(s[i].amount >= s[j].amount){
            temp[k] = s[i];
            i++;
            k++;
        }else{
            temp[k] = s[j];
            j++;
            k++;
        }
     }

     while(i <= mid){
        temp[k] = s[i];
        i++;
        k++;
     }

     while(j <= high){
        temp[k] = s[j];
        k++;
        j++;
     }

     for(i= low; i<= high ;i++){
        s[i] = temp[i];
     }
}
void mergeSort(struct Sales s[], int low, int high) {
    if(low < high){
        int mid = (low + high)/2;

        mergeSort(s , low , mid);
        mergeSort(s, mid+1 , high);

        merge(s , low ,mid , high);
    }
};

int main()
{
    struct Sales s[5] = {
        {101, "Amit", "Laptop", 2, 90000},
        {102, "Riya", "Mobile", 3, 45000},
        {103, "Rahul", "Tablet", 1, 25000},
        {104, "Sneha", "TV", 2, 70000},
        {105, "Priya", "Watch", 4, 12000}};

        int i;
        mergeSort(s , 0 , 4);

        printf("\n------SALES DATA IN DESCENDING ORDER----\n");
        printf("\nID\tCustomer\tProduct\tQuantity\tAmount\n");

        for(i=0;i<5;i++){
             printf("%d\t%s\t\t%s\t\t%d\t\t%.2f\n",
               s[i].id, s[i].customer, s[i].product,
               s[i].quantity, s[i].amount);
        }
}