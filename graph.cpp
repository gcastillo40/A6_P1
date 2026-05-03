#include "graph.h"
#include <queue>
#include <stack>

Graph::Graph(int maxV)
{
    maxVertices = maxV;
    numVertices = 0;
    vertices = nullptr;

    visited = new bool[maxVertices];
    for(int i = 0; i < maxVertices; i++)
        visited[i] = false;

    adjMatrix = new int*[maxVertices];
    for(int i = 0; i < maxVertices; i++){
        adjMatrix[i] = new int[maxVertices];
        for (int j = 0; j < maxVertices; j++)
            adjMatrix[i][j] = 0;
    }
}

Graph::~Graph()
{
    delete[] visited;

    for(int i = 0; i < maxVertices; i++)
        delete[] adjMatrix[i];

    delete[] adjMatrix;

    vertex* tempVertex;
    while(vertices)
    {
        edge* tempEdge;
        while(vertices->aHead)
        {
            tempEdge = vertices->aHead;
            vertices->aHead = vertices->aHead->eNext;
            delete tempEdge;
        }
        tempVertex = vertices;
        vertices = vertices->vNext;
        delete tempVertex;
    }
}

void Graph::addVertex(char data)
{
    vertex* newVertex = new vertex;
    newVertex->data = data;
    newVertex->vNext = vertices;
    vertices = newVertex;
    newVertex->aHead = nullptr;
    numVertices++;
}

void Graph::addEdge(char src, char dest, int weight)
{
    vertex* srcVertex = vertices;
    vertex* destVertex = vertices;

    while(srcVertex && srcVertex->data != src)
        srcVertex = srcVertex->vNext;

    while(destVertex && destVertex->data != dest)
        destVertex = destVertex->vNext;

    edge* newEdge = new edge;
    newEdge->dest = destVertex;
    newEdge->weight = weight;
    newEdge->eNext = srcVertex->aHead;
    srcVertex->aHead = newEdge;

    newEdge = new edge;
    newEdge->dest = srcVertex;
    newEdge->weight = weight;
    newEdge->eNext = destVertex->aHead;
    destVertex->aHead = newEdge;

    int s = src - 'A';
    int d = dest - 'A';
    adjMatrix[s][d] = weight;
    adjMatrix[d][s] = weight;
}

void Graph::removeEdge(char src, char dest)
{
    vertex* srcVertex = vertices;
    vertex* destVertex = vertices;

    while(srcVertex && srcVertex->data != src)
        srcVertex = srcVertex->vNext;

    while(destVertex && destVertex->data != dest)
        destVertex = destVertex->vNext;

    edge* curr = srcVertex->aHead;
    edge* prev = nullptr;

    while(curr)
    {
        if(curr->dest == destVertex)
        {
            if(prev) prev->eNext = curr->eNext;
            else srcVertex->aHead = curr->eNext;
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->eNext;
    }

    curr = destVertex->aHead;
    prev = nullptr;

    while(curr)
    {
        if(curr->dest == srcVertex)
        {
            if(prev) prev->eNext = curr->eNext;
            else destVertex->aHead = curr->eNext;
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->eNext;
    }

    int s = src - 'A';
    int d = dest - 'A';
    adjMatrix[s][d] = 0;
    adjMatrix[d][s] = 0;
}

void Graph::bfsL(char start)
{
    for(int i = 0; i < maxVertices; i++)
        visited[i] = false;

    queue<vertex*> q;

    vertex* startVertex = vertices;
    while(startVertex && startVertex->data != start)
        startVertex = startVertex->vNext;

    cout << "BFS (List): ";

    q.push(startVertex);
    visited[start - 'A'] = true;

    while(!q.empty())
    {
        vertex* current = q.front();
        q.pop();

        cout << current->data << " ";

        for(edge* e = current->aHead; e != nullptr; e = e->eNext)
        {
            int i = e->dest->data - 'A';
            if(!visited[i])
            {
                visited[i] = true;
                q.push(e->dest);
            }
        }
    }
    cout << endl;
}

void Graph::bfsM(char start)
{
    for(int i = 0; i < maxVertices; i++)
        visited[i] = false;

    queue<int> q;
    int s = start - 'A';

    cout << "BFS (Matrix): ";

    q.push(s);
    visited[s] = true;

    while(!q.empty())
    {
        int current = q.front();
        q.pop();

        cout << char(current + 'A') << " ";

        for(int i = 0; i < maxVertices; i++)
        {
            if(adjMatrix[current][i] != 0 && !visited[i])
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << endl;
}

void Graph::dfsL(char start)
{
    for(int i = 0; i < maxVertices; i++)
        visited[i] = false;

    stack<vertex*> s;

    vertex* startVertex = vertices;
    while(startVertex && startVertex->data != start)
        startVertex = startVertex->vNext;

    cout << "DFS (List): ";

    s.push(startVertex);

    while(!s.empty())
    {
        vertex* current = s.top();
        s.pop();

        int i = current->data - 'A';

        if(!visited[i])
        {
            visited[i] = true;
            cout << current->data << " ";

            for(edge* e = current->aHead; e != nullptr; e = e->eNext)
            {
                int j = e->dest->data - 'A';
                if(!visited[j])
                    s.push(e->dest);
            }
        }
    }
    cout << endl;
}

void Graph::dfsM(char start)
{
    for(int i = 0; i < maxVertices; i++)
        visited[i] = false;

    stack<int> s;
    int startIndex = start - 'A';

    cout << "DFS (Matrix): ";

    s.push(startIndex);

    while(!s.empty())
    {
        int current = s.top();
        s.pop();

        if(!visited[current])
        {
            visited[current] = true;
            cout << char(current + 'A') << " ";

            for(int i = maxVertices - 1; i >= 0; i--)
            {
                if(adjMatrix[current][i] != 0 && !visited[i])
                    s.push(i);
            }
        }
    }
    cout << endl;
}

void Graph::connectedComponents()
{
    for(int i = 0; i < maxVertices; i++)
        visited[i] = false;

    int count = 0;
    cout << "Connected Components:\n";

    for(vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        int index = v->data - 'A';

        if(!visited[index])
        {
            count++;
            cout << "Component " << count << ": ";

            stack<vertex*> s;
            s.push(v);

            while(!s.empty())
            {
                vertex* current = s.top();
                s.pop();

                int i = current->data - 'A';

                if(!visited[i])
                {
                    visited[i] = true;
                    cout << current->data << " ";

                    for(edge* e = current->aHead; e != nullptr; e = e->eNext)
                    {
                        int j = e->dest->data - 'A';
                        if(!visited[j])
                            s.push(e->dest);
                    }
                }
            }
            cout << endl;
        }
    }
}

void Graph::displayList()
{
    for(vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        cout << v->data << " -> ";
        for(edge* e = v->aHead; e != nullptr; e = e->eNext)
            cout << e->dest->data << " (" << e->weight << ") -> ";
        cout << "null\n";
    }
    cout << endl;
}

void Graph::displayMatrix()
{
    cout << "     ";
    for(int i = 0; i < maxVertices; i++)
        cout << setw(3) << char('A' + i) << " ";
    cout << endl;

    for(int i = 0; i < maxVertices; i++)
        cout << "-----";
    cout << endl;

    for(int i = 0; i < maxVertices; i++)
    {
        cout << setw(3) << char('A' + i) << " |";
        for(int j = 0; j < maxVertices; j++)
            cout << setw(3) << adjMatrix[i][j] << " ";
        cout << endl;
    }
}