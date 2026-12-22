#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    const char *edge[] = {"AB", "AC", "BD", "BE", "CF",
                          "CG", "DH", "EH", "FH", "GH"};
    for (int i = 0; i < 10; i++) {
        ConnectNode(FindNode(G, edge[i][0]), FindNode(G, edge[i][1]));
    }

    cout << "Adjacency List:" << endl;
    PrintInfoGraph(G);

    cout << "\nDFS : ";
    ResetVisited(G);
    PrintDFS(G, FindNode(G, 'A'));

    cout << "\nBFS : ";
    PrintBFS(G, FindNode(G, 'A'));
    cout << endl;
    return 0;
}