
#include <stdio.h>
#include <string.h>

#define MAX_CITIES 20
#define NAME_LEN 50

typedef struct
{
    char name[MAX_CITIES][NAME_LEN];
    int adj[MAX_CITIES][MAX_CITIES];
    int count;
} Graph;

void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

int readInt(char *prompt, int min, int max)
{
    int value, result;

    while (1)
    {
        printf("%s", prompt);
        result = scanf("%d", &value);
        clearInputBuffer();

        if (result == 1 && value >= min && value <= max)
            return value;

        printf("Invalid input!\n");
    }
}

void readLine(char *prompt, char *buffer, int size)
{
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

void initializeGraph(Graph *g)
{
    int i, j;

    g->count = 0;

    for (i = 0; i < MAX_CITIES; i++)
        for (j = 0; j < MAX_CITIES; j++)
            g->adj[i][j] = 0;
}

int findCity(Graph *g, char *name)
{
    int i;

    for (i = 0; i < g->count; i++)
    {
        if (strcmp(g->name[i], name) == 0)
            return i;
    }

    return -1;
}

void addCity(Graph *g)
{
    char name[NAME_LEN];

    if (g->count >= MAX_CITIES)
    {
        printf("City limit reached!\n");
        return;
    }

    readLine("Enter city name: ", name, NAME_LEN);

    if (name[0] == '\0')
    {
        printf("City name cannot be empty.\n");
        return;
    }

    if (findCity(g, name) != -1)
    {
        printf("City already exists!\n");
        return;
    }

    strcpy(g->name[g->count], name);
    g->count++;

    printf("City added successfully!\n");
}

void showCities(Graph *g)
{
    int i;

    if (g->count == 0)
    {
        printf("No cities available!\n");
        return;
    }

    printf("\n--- City List ---\n");

    for (i = 0; i < g->count; i++)
        printf("%d. %s\n", i + 1, g->name[i]);
}

void addRoute(Graph *g)
{
    int a, b;

    if (g->count < 2)
    {
        printf("Add at least two cities first.\n");
        return;
    }

    showCities(g);

    a = readInt("Enter source city ID: ", 1, g->count) - 1;
    b = readInt("Enter destination city ID: ", 1, g->count) - 1;

    if (a == b)
    {
        printf("Select two different cities.\n");
        return;
    }

    g->adj[a][b] = 1;
    g->adj[b][a] = 1;

    printf("Route added successfully!\n");
}

void displayGraph(Graph *g)
{
    int i, j, found;

    printf("\n--- City Connections ---\n");

    for (i = 0; i < g->count; i++)
    {
        printf("%s: ", g->name[i]);
        found = 0;

        for (j = 0; j < g->count; j++)
        {
            if (g->adj[i][j])
            {
                printf("%s ", g->name[j]);
                found = 1;
            }
        }

        if (!found)
            printf("No connections");

        printf("\n");
    }
}

void printPath(Graph *g, int parent[],
               int start, int end)
{
    int path[MAX_CITIES];
    int length = 0;
    int current = end;
    int i;

    while (current != -1 && length < MAX_CITIES)
    {
        path[length++] = current;

        if (current == start)
            break;

        current = parent[current];
    }

    if (length == 0 || path[length - 1] != start)
    {
        printf("No route found!\n");
        return;
    }

    printf("Route: ");

    for (i = length - 1; i >= 0; i--)
    {
        printf("%s", g->name[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nConnections: %d\n", length - 1);
}

// BREADTH FIRST SEARCH

void bfsRoute(Graph *g)
{
    int start, end;
    int queue[MAX_CITIES];
    int visited[MAX_CITIES] = {0};
    int parent[MAX_CITIES];
    int front = 0, rear = 0;
    int i, current;

    if (g->count < 2)
    {
        printf("Add at least two cities first.\n");
        return;
    }

    showCities(g);

    start = readInt("Start city ID: ", 1, g->count) - 1;
    end = readInt("Destination city ID: ", 1, g->count) - 1;

    for (i = 0; i < g->count; i++)
        parent[i] = -1;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear)
    {
        current = queue[front++];

        if (current == end)
            break;

        for (i = 0; i < g->count; i++)
        {
            if (g->adj[current][i] && !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    printf("\nBFS Result:\n");

    if (!visited[end])
        printf("No route exists!\n");
    else
        printPath(g, parent, start, end);
}

// DEPTH FIRST SEARCH

int dfsVisit(Graph *g, int current, int end,
             int visited[], int parent[])
{
    int i;

    visited[current] = 1;

    if (current == end)
        return 1;

    for (i = 0; i < g->count; i++)
    {
        if (g->adj[current][i] && !visited[i])
        {
            parent[i] = current;

            if (dfsVisit(g, i, end, visited, parent))
                return 1;
        }
    }

    return 0;
}

void dfsRoute(Graph *g)
{
    int start, end;
    int visited[MAX_CITIES] = {0};
    int parent[MAX_CITIES];
    int i, found;

    if (g->count < 2)
    {
        printf("Add at least two cities first.\n");
        return;
    }

    showCities(g);

    start = readInt("Start city ID: ", 1, g->count) - 1;
    end = readInt("Destination city ID: ", 1, g->count) - 1;

    for (i = 0; i < g->count; i++)
        parent[i] = -1;

    found = dfsVisit(g, start, end, visited, parent);

    printf("\nDFS Result:\n");

    if (!found)
        printf("No route exists!\n");
    else
        printPath(g, parent, start, end);
}

// SAMPLE CITY DATA

void loadSampleData(Graph *g)
{
    char *cities[] = {
        "Jaipur", "Delhi", "Agra",
        "Ajmer", "Udaipur", "Jodhpur"};

    int routes[][2] = {
        {0, 1}, {1, 2}, {0, 3}, {3, 4}, {0, 5}, {5, 4}, {2, 4}};

    int i;

    for (i = 0; i < 6; i++)
        strcpy(g->name[g->count++], cities[i]);

    for (i = 0; i < 7; i++)
    {
        int a = routes[i][0];
        int b = routes[i][1];

        g->adj[a][b] = 1;
        g->adj[b][a] = 1;
    }
}

// MAIN FUNCTION

int main()
{
    Graph cityGraph;
    int choice;

    initializeGraph(&cityGraph);
    loadSampleData(&cityGraph);

    do
    {
        printf("\n================================\n");
        printf("    CITY ROUTE FINDING SYSTEM\n");
        printf("================================\n");

        printf("1. Add City\n");
        printf("2. Add Route\n");
        printf("3. Display Cities\n");
        printf("4. Display Connections\n");
        printf("5. Find Route Using BFS\n");
        printf("6. Find Route Using DFS\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ", 0, 6);

        switch (choice)
        {
        case 1:
            addCity(&cityGraph);
            break;

        case 2:
            addRoute(&cityGraph);
            break;

        case 3:
            showCities(&cityGraph);
            break;

        case 4:
            displayGraph(&cityGraph);
            break;

        case 5:
            bfsRoute(&cityGraph);
            break;

        case 6:
            dfsRoute(&cityGraph);
            break;

        case 0:
            printf("Thank you!\n");
            break;
        }

    } while (choice != 0);

    return 0;
}
