/* Write a program to represent a graph of your city using adjacency matrix
/adjacency list. Nodes should represent the various areas in the city and links
should represent the distance between them. Find the shortest path of your
college from your home using Dijkstra's algorithm */

/*
     CITY GRAPH AND DISTANCE
     A = home
     B,D,E = Other city areas
     C = College

     Connection
     A - B = 4km
     A - E = 2km
     B - E = 1km
     B - D = 5km
     B - C = 7km
     D - C = 2km
     D - E = 8km

*/

#include <stdio.h>
#define INF 999 // for infinity

void printPath(int parent[] , int city){
    if(city == -1)
       return;

    printPath(parent , parent[city]);
    printf("%c", city+'A');

    if(city != 2)
       printf(" -> ");
}


int main()
{
    int graph[5][5] = {
        {0, 4, INF, INF, 2},
        {4, 0, 7, 5, 1},
        {INF, 7, 0, 2, INF},
        {INF, 5, 2, 0, 8},
        {2, 1, INF, 8, 0},
    };
   // dist[] : store the shortest distance from home
   // visited[] : checks whether a city is already visited
   // parent[] : store the previous city in the shortest path
   // u : currect selected  city

    int dist[5], visited[5] = {0};
    int parent[5];
    int i, j, u, min;

    // Starting point : A(home)
    for (i = 0; i < 5; i++)
    {
        dist[i] = INF;  // set distance infinity intially
        parent[i] = -1; //no city has a previous city
    }

    dist[0] = 0; //starting not has 0 distance

    // Dijkstra's Algorithm
    for (i = 0; i < 5; i++)
    {
        min = INF;
        u = -1;

        for (j = 0; j < 5; j++)  // find the nearest unvisited city
        {
            if (!visited[j] && dist[j] < min)
            {
                min = dist[j];  //new smallest distance
                u = j;          // selected city number in u
            }
        }
        if (u == -1)
            break;

        visited[u] = 1;
    // graph[u][j] != INF => checks whether a direct road exit between the selected cities
    // !visited[j] : check whether the connected city is not already visited
    // dist[u] + graph[u][j] < dist[j]  => checks whether travelling the selected city gives us shorter distance


        for (j = 0; j < 5; j++)
        {
            if (graph[u][j] != INF && !visited[j] && dist[u] + graph[u][j] < dist[j])
            {
                dist[j] = dist[u] + graph[u][j];  //update the distance and stores the new shorter distance
                parent[j] = u;  //previous city used to reach this city
            }
        }
    }
    // Parent Need : we need to print the actual route
   
   printf("Shortest Path :");
   printPath(parent, 2);

   printf("\n Total Distance = %dkm", dist[2]);
    return 0;
}