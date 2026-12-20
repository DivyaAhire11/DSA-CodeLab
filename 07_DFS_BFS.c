/* Represent a city map as a graph using adjacency list/matrix and perform DFS
and BFS. Visualize traversal using tools or GUI. */

// DFS explores cities deeply, while BFS explores cities level by level

#include <stdio.h>
#define n 5

/* Connection

   A -> B , C
   B -> A , D , E
   C -> A , E
   D -> B , E
   E -> C , D , B

*/

// Adjacency Matrix
int graph[n][n] = {
    {0, 1, 1, 0, 0},
    {1, 0, 0, 1, 1},
    {1, 0, 0, 0, 1},
    {0, 1, 0, 0, 1},
    {0, 1, 1, 1, 0}};

int visited[n];

// DFS Traversal
void DFS(int city)
{
    printf(" %d\t", city); // print first node
    visited[city] = 1;     // make start node visited

    for (int i = 0; i < n; i++)
    {
        if (graph[city][i] == 1 && visited[i] == 0) // node which is adjacent but not visited
        {
            DFS(i);
        }
    }
}
void BFS(int start)
{
    int queue[n], front = 0, rear = 0;

    for (int i = 0; i < n; i++) // initialise all visited 0
        visited[i] = 0;

    queue[rear++] = start; // put starting vertex into queue
    visited[start] = 1;    // make it visited

    while (front < rear)
    {
        int city = queue[front++]; // remove that vertext and print
        printf(" %d\t", city);

        for (int i = 0; i < n; i++)
        {
            if (graph[city][i] == 1 && visited[i] == 0)  // those vertex which are adjacent and not visited
            {
                queue[rear++] = i; //put in queue
                visited[i] = 1;    //make them visited
            }
        }
    }
}
int main()
{
    int start;

    printf("----------City Map( 0 to 4)---------\n");

    printf("\n Enter Starting city(0 - 4) : ");
    scanf("%d", &start);

    if (start < 0 || start >= n)
    {
        printf("Invalid City!");
        return 0;
    }

    printf("\n----------DFS Traversal---------\n");
    for (int i = 0; i < n; i++) // initialize the visited->0
        visited[i] = 0;

    DFS(start);

    printf("\n----------BFS Traversal--------\n");
    BFS(start);

    return 0;
}