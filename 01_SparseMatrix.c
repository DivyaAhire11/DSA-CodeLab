/* Write a program to represent a sparse matrix using array and perform
 transpose. Compare performance for large datasets and analyze efficiency */
 
 #include <stdio.h>

 int main(){
    int rows, cols, i, j,cnt =0;
     int A[100][100];
     int T[100][3];

    printf("Enter number of rows:");
    scanf("%d",&rows);

    printf("Enter number of columns:");
    scanf("%d",&cols);

    if(rows <= 0 || cols <= 0){
        printf("\n Invalid input for rows or columns. Please enter positive integers.");
        return 0; 
    }
   
    printf("\nEnter the elements of the matrix:\n");
    for(i=0;i<rows;i++){
        for(j=0;j<cols;j++){
            scanf("%d",&A[i][j]);
           
            if(A[i][j]!=0){
                cnt++;
            }
        }
    }
    
    T[0][0] = rows;
    T[0][1] = cols;
    T[0][2] = cnt;

    int k=1;
    
    for(i=0;i<rows;i++){
        for(j=0;j<cols;j++){
            if(A[i][j] != 0){
                T[k][0] = i;
                T[k][1] = j;
                T[k][2] = A[i][j];
                k++;
            }
        }
    }

    printf("\n------- Triplet Representation: --------\n");
    printf(" Row\tColumn\tValue\n");
    printf("%d\t%d\t%d\n",T[0][0],T[0][1],T[0][2]);
    
    
    for(i=1;i<=cnt;i++)
        printf("%d\t%d\t%d\n",T[i][0],T[i][1],T[i][2]);


    printf("\n------ Transpose of Sparse Matrix:--------\n");
    printf(" Row\tColumn\tValue\n");
    printf("%d\t%d\t%d\n",T[0][1],T[0][0],T[0][2]);

    for(j=0;j<cols;j++){
        for(i=1;i<=cnt;i++){
            if(T[i][1] == j){
                printf("%d\t%d\t%d\n",T[i][1],T[i][0],T[i][2]);
            }
        }
    }
    return 0;
 }