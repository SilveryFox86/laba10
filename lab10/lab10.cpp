#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define INF INT_MAX

typedef struct {
    int* items;
    int front;
    int rear;
    int capacity;
} Queue;

void initQueue(Queue* q, int capacity) {
    q->items = (int*)malloc(capacity * sizeof(int));
    q->front = -1;
    q->rear = -1;
    q->capacity = capacity;
}

void freeQueue(Queue* q) {
    free(q->items);
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    if (q->rear == q->capacity - 1) {
        printf("Очередь переполнена\n");
    }
    else {
        if (q->front == -1) {
            q->front = 0;
        }
        q->rear++;
        q->items[q->rear] = value;
    }
}

int dequeue(Queue* q) {
    int item;
    if (isEmpty(q)) {
        printf("Очередь пуста\n");
        item = -1;
    }
    else {
        item = q->items[q->front];
        q->front++;
        if (q->front > q->rear) {
            q->front = q->rear = -1;
        }
    }
    return item;
}

int** createGraph(int n) {
    int** graph = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        graph[i] = (int*)calloc(n, sizeof(int));
    }
    return graph;
}

int** createDistanceMatrix(int n) {
    int** distMatrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        distMatrix[i] = (int*)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            if (i == j) {
                distMatrix[i][j] = 0;
            }
            else {
                distMatrix[i][j] = INF;
            }
        }
    }
    return distMatrix;
}

void freeGraph(int** graph, int n) {
    for (int i = 0; i < n; i++) {
        free(graph[i]);
    }
    free(graph);
}

void freeDistanceMatrix(int** distMatrix, int n) {
    for (int i = 0; i < n; i++) {
        free(distMatrix[i]);
    }
    free(distMatrix);
}

void generateUndirectedGraph(int** graph, int n, int isWeighted) {
    printf("Генерация случайного неориентированного %sграфа...\n", isWeighted ? "взвешенного " : "");

    int minEdges = n - 1;
    int maxEdges = n * (n - 1) / 2;
    int targetEdges = minEdges + rand() % (maxEdges - minEdges + 1);

    int edgesAdded = 0;

    for (int i = 1; i < n; i++) {
        int j = rand() % i;
        if (isWeighted) {
            graph[i][j] = rand() % 10 + 1;
            graph[j][i] = graph[i][j];
        }
        else {
            graph[i][j] = 1;
            graph[j][i] = 1;
        }
        edgesAdded++;
    }

    while (edgesAdded < targetEdges) {
        int i = rand() % n;
        int j = rand() % n;

        if (i != j && graph[i][j] == 0) {
            if (isWeighted) {
                graph[i][j] = rand() % 10 + 1;
                graph[j][i] = graph[i][j];
            }
            else {
                graph[i][j] = 1;
                graph[j][i] = 1;
            }
            edgesAdded++;
        }
    }

    printf("Сгенерировано %d рёбер (из возможных %d)\n", edgesAdded, maxEdges);
}

void generateDirectedGraph(int** graph, int n, int isWeighted) {
    printf("Генерация случайного ориентированного %sграфа...\n", isWeighted ? "взвешенного " : "");

    int minEdges = n - 1;
    int maxEdges = n * (n - 1);
    int targetEdges = minEdges + rand() % (maxEdges - minEdges + 1);

    int edgesAdded = 0;

    for (int i = 1; i < n; i++) {
        int j = rand() % i;
        if (rand() % 2 == 0) {
            if (isWeighted) {
                graph[i][j] = rand() % 10 + 1;
            }
            else {
                graph[i][j] = 1;
            }
        }
        else {
            if (isWeighted) {
                graph[j][i] = rand() % 10 + 1;
            }
            else {
                graph[j][i] = 1;
            }
        }
        edgesAdded++;
    }

    while (edgesAdded < targetEdges) {
        int i = rand() % n;
        int j = rand() % n;

        if (i != j && graph[i][j] == 0) {
            if (isWeighted) {
                graph[i][j] = rand() % 10 + 1;
            }
            else {
                graph[i][j] = 1;
            }
            edgesAdded++;
        }
    }

    printf("Сгенерировано %d рёбер (из возможных %d)\n", edgesAdded, maxEdges);
}

void printMatrix(int** graph, int n) {
    printf("Матрица смежности:\n");
    printf("   ");
    for (int i = 0; i < n; i++) {
        printf("%3d", i);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d", i);
        for (int j = 0; j < n; j++) {
            printf("%3d", graph[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void printDistanceMatrix(int** distMatrix, int n) {
    printf("Матрица дальности (расстояний):\n");
    printf("   ");
    for (int i = 0; i < n; i++) {
        printf("%5d", i);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%3d", i);
        for (int j = 0; j < n; j++) {
            if (distMatrix[i][j] == INF) {
                printf("   INF");
            }
            else {
                printf("%5d", distMatrix[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void findDistancesUnweighted(int** graph, int n, int start, int* distances) {
    Queue q;
    initQueue(&q, n);

    for (int i = 0; i < n; i++) {
        distances[i] = -1;
    }

    distances[start] = 0;
    enqueue(&q, start);

    while (!isEmpty(&q)) {
        int current = dequeue(&q);

        for (int i = 0; i < n; i++) {
            if (graph[current][i] != 0 && distances[i] == -1) {
                distances[i] = distances[current] + 1;
                enqueue(&q, i);
            }
        }
    }

    freeQueue(&q);
}

void findDistancesWeighted(int** graph, int n, int start, int* distances) {
    int* visited = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        distances[i] = INF;
    }
    distances[start] = 0;

    for (int count = 0; count < n - 1; count++) {
        int min = INF, min_index = -1;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && distances[v] <= min) {
                min = distances[v];
                min_index = v;
            }
        }

        if (min_index == -1) break;

        visited[min_index] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[min_index][v] != 0 &&
                distances[min_index] != INF &&
                distances[min_index] + graph[min_index][v] < distances[v]) {
                distances[v] = distances[min_index] + graph[min_index][v];
            }
        }
    }

    free(visited);
}

void buildDistanceMatrixFloydWarshall(int** graph, int n, int** distMatrix, int isWeighted) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                distMatrix[i][j] = 0;
            }
            else if (graph[i][j] != 0) {
                distMatrix[i][j] = isWeighted ? graph[i][j] : 1;
            }
            else {
                distMatrix[i][j] = INF;
            }
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (distMatrix[i][k] != INF && distMatrix[k][j] != INF &&
                    distMatrix[i][k] + distMatrix[k][j] < distMatrix[i][j]) {
                    distMatrix[i][j] = distMatrix[i][k] + distMatrix[k][j];
                }
            }
        }
    }
}

void findEccentricitiesFromDistanceMatrix(int** distMatrix, int n, int* eccentricities) {
    for (int i = 0; i < n; i++) {
        eccentricities[i] = -1;
        for (int j = 0; j < n; j++) {
            if (i != j && distMatrix[i][j] != INF) {
                if (distMatrix[i][j] > eccentricities[i]) {
                    eccentricities[i] = distMatrix[i][j];
                }
            }
        }
    }
}

int findGraphMedian(int** distMatrix, int n) {
    int* sumDistances = (int*)calloc(n, sizeof(int));
    int minSum = INF;
    int medianVertex = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (distMatrix[i][j] != INF) {
                sumDistances[i] += distMatrix[i][j];
            }
        }
        if (sumDistances[i] < minSum) {
            minSum = sumDistances[i];
            medianVertex = i;
        }
    }

    printf("Суммы расстояний от вершин:\n");
    for (int i = 0; i < n; i++) {
        printf("Вершина %d: %d\n", i, sumDistances[i]);
    }

    free(sumDistances);
    return medianVertex;
}

void analyzeGraphFromDistanceMatrix(int** distMatrix, int n) {
    int* eccentricities = (int*)malloc(n * sizeof(int));
    findEccentricitiesFromDistanceMatrix(distMatrix, n, eccentricities);

    printf("Эксцентриситеты вершин:\n");
    for (int i = 0; i < n; i++) {
        printf("Вершина %d: %d\n", i, eccentricities[i]);
    }
    printf("\n");

    int radius = INF;
    int diameter = -1;

    for (int i = 0; i < n; i++) {
        if (eccentricities[i] != -1) {
            if (eccentricities[i] < radius) {
                radius = eccentricities[i];
            }
            if (eccentricities[i] > diameter) {
                diameter = eccentricities[i];
            }
        }
    }

    printf("Радиус графа: %d\n", radius);
    printf("Диаметр графа: %d\n", diameter);

    printf("Центральные вершины: ");
    for (int i = 0; i < n; i++) {
        if (eccentricities[i] == radius) {
            printf("%d ", i);
        }
    }
    printf("\n");

    printf("Периферийные вершины: ");
    for (int i = 0; i < n; i++) {
        if (eccentricities[i] == diameter) {
            printf("%d ", i);
        }
    }
    printf("\n");

    int median = findGraphMedian(distMatrix, n);
    if (median != -1) {
        printf("Центр тяжести: вершина %d\n", median);
    }
    else {
        printf("Центр тяжести не найден\n");
    }
    printf("\n");

    free(eccentricities);
}

void printDistances(int* distances, int n, int start) {
    printf("Расстояния от вершины %d:\n", start);
    for (int i = 0; i < n; i++) {
        if (distances[i] == INF || distances[i] == -1) {
            printf("До вершины %d: недостижима\n", i);
        }
        else {
            printf("До вершины %d: %d\n", i, distances[i]);
        }
    }
    printf("\n");
}

int safeInputInt(const char* prompt) {
    int n;
    char buffer[100];
    int success = 0;

    while (!success) {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Ошибка ввода!\n");
            continue;
        }

        char* endptr;
        n = strtol(buffer, &endptr, 10);

        if (*endptr != '\n' && *endptr != '\0') {
            while (*endptr != '\0' && isspace(*endptr)) {
                endptr++;
            }
            if (*endptr != '\0') {
                printf("Ошибка: введите целое число!\n");
                continue;
            }
        }

        success = 1;
    }

    return n;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int n = 0;
    int isWeighted = 1;
    int isDirected = 0;

    n = safeInputInt("write number of verts: ");

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--weighted") == 0) {
                isWeighted = 1;
            }
            else if (strcmp(argv[i], "-u") == 0 || strcmp(argv[i], "--unweighted") == 0) {
                isWeighted = 0;
            }
            else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--directed") == 0) {
                isDirected = 1;
            }
            else if (strcmp(argv[i], "-ud") == 0 || strcmp(argv[i], "--undirected") == 0) {
                isDirected = 0;
            }
            else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
                n = atoi(argv[i + 1]);
                i++;
            }
            else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
                printf("Использование: %s [опции]\n", argv[0]);
                printf("Опции:\n");
                printf("  -w, --weighted    Взвешенный граф\n");
                printf("  -u, --unweighted  Невзвешенный граф\n");
                printf("  -d, --directed    Ориентированный граф\n");
                printf("  -ud, --undirected Неориентированный граф\n");
                printf("  -n <число>        Количество вершин\n");
                printf("  -h, --help        Справка\n");
                return 0;
            }
        }
    }

    printf("=== АНАЛИЗ ГРАФОВ С МАТРИЦЕЙ ДАЛЬНОСТИ ===\n");
    printf("Количество вершин: %d\n", n);
    printf("Тип графа: %s %s\n",
        isDirected ? "Ориентированный" : "Неориентированный",
        isWeighted ? "взвешенный" : "невзвешенный");

    int** graph = createGraph(n);
    int** distMatrix = createDistanceMatrix(n);
    int* distances = (int*)malloc(n * sizeof(int));

    if (isDirected) {
        generateDirectedGraph(graph, n, isWeighted);
    }
    else {
        generateUndirectedGraph(graph, n, isWeighted);
    }

    printMatrix(graph, n);

    printf("Построение матрицы дальности...\n");
    buildDistanceMatrixFloydWarshall(graph, n, distMatrix, isWeighted);
    printDistanceMatrix(distMatrix, n);

    int startVertex = rand() % n;
    printf("Стартовая вершина для анализа: %d\n\n", startVertex);

    if (isWeighted) {
        findDistancesWeighted(graph, n, startVertex, distances);
    }
    else {
        findDistancesUnweighted(graph, n, startVertex, distances);
    }

    printDistances(distances, n, startVertex);

    printf("=== АНАЛИЗ ГРАФА ИЗ МАТРИЦЫ ДАЛЬНОСТИ ===\n");
    analyzeGraphFromDistanceMatrix(distMatrix, n);

    free(distances);
    freeGraph(graph, n);
    freeDistanceMatrix(distMatrix, n);

    return 0;
}