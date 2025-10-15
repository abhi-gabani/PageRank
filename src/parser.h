// #ifndef GRAPH_PARSER_H
// #define GRAPH_PARSER_H
// #define MAX_NODES 100  
// #define MAX_LINE_LENGTH 256
// // #include "graph.h"
// typedef struct node {
//     char name[MAX_LINE_LENGTH];
// } node_t;

// typedef struct graph {
//     node_t nodes[MAX_NODES];
//     int num_nodes;
//     int chokthu[MAX_NODES][MAX_NODES];
//     char name[256];
// } graph_t;

// graph_t parse_graph(const char *filename);

// #endif
#ifndef PARSER_H
#define PARSER_H

#define MAX_NODES 100  
#define MAX_LINE_LENGTH 257

typedef struct node {
    char name[MAX_LINE_LENGTH];
} node_t;

typedef struct graph {
    node_t nodes[MAX_NODES];
    int num_nodes;
    int chokthu[MAX_NODES][MAX_NODES];
    char name[257];
} graph_t;

graph_t graph_init(const char *name);
void free_graph(graph_t *graphh);
int findNodeIndex(graph_t *graph, const char *nodeName);
void addNode(graph_t *graph, const char *nodeName);
void addEdge(graph_t *graph, int source, int destination);
graph_t parse_graph(const char *filename);
int countEdges(graph_t *graph);
int minInDegree(graph_t *graph);
int maxInDegree(graph_t *graph);
int minOutDegree(graph_t *graph);
int maxOutDegree(graph_t *graph);
void printGraph(const char *filename);

#endif /* GRAPH_H */
