#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

struct edge
{
    struct vertex* dest;
    edge* eNext;
    int weight;
};

struct vertex
{
    char data;
    vertex* vNext;
    edge* aHead;
};

class Graph
{
    private:
        vertex* vertices;
        int** adjMatrix;
        bool* visited;
        int maxVertices;
        int numVertices;

    public:
        Graph(int maxV);
        ~Graph();

        void addVertex(char data);
        void addEdge(char src, char dest, int weight);
        void removeVertex(char data);
        void removeEdge(char src, char dest);

        void bfsL(char start);
        void bfsM(char start);
        void dfsL(char start);
        void dfsM(char start);

        void connectedComponents(); // ✅ final task

        void displayList();
        void displayMatrix();
};

#endif