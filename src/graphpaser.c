
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NODES 100  
#define MAX_LINE_LENGTH 257

typedef struct node {
    char name[MAX_LINE_LENGTH];
} node_t;

typedef struct graph {
    node_t nodes[MAX_NODES];
    int num_nodes;
    int chokthu[MAX_NODES][MAX_NODES];
    // char name[257];
} graph_t;

graph_t graph_init(const char *name) {
    graph_t akruti;
    // strcpy(akruti.name, name);
    // strncpy(akruti.name, name, MAX_LINE_LENGTH);
    akruti.num_nodes = 0;
    memset(akruti.chokthu, 0, sizeof(akruti.chokthu));
    memset(akruti.nodes, 0, sizeof(akruti.nodes));
    return akruti;
}

void free_graph (graph_t *graphh) {
    graphh = NULL;
}

int findNodeIndex(graph_t *graph, const char *nodeName) {
    for (int i = 0; i < graph->num_nodes; i++) {
        if (strcmp(graph->nodes[i].name, nodeName) == 0) {
            return i;
        }
    }
    return -1; // Node not found
}

void addNode(graph_t *graph, const char *nodeName) {
    if (graph->num_nodes < MAX_NODES) {
        if (findNodeIndex(graph, nodeName) == -1){
            // strcpy(graph->nodes[graph->num_nodes].name, nodeName);
            strncpy(graph->nodes[graph->num_nodes].name, nodeName, MAX_LINE_LENGTH);
            graph->num_nodes++;
        }
    } else {
        printf("Maximum number of nodes reached.\n");
        exit(1);
    }
}

void addEdge(graph_t *graph, int source, int destination) {
    if (source >= 0 && source < graph->num_nodes && destination >= 0 && destination < graph->num_nodes) {
        graph->chokthu[source][destination]++;
    } else {
        printf("Invalid source or destination node.\n");
        exit(1);
    }
}

int countEdges(graph_t *graph) {
    int edgeCount = 0;
    for (int i = 0; i < graph->num_nodes; i++) {
        for (int j = 0; j < graph->num_nodes; j++) {
            int c =graph->chokthu[i][j];
                edgeCount= edgeCount + c;
            
        }
    }
    return edgeCount;
}

int minInDegree(graph_t *graph) {
    int minIn = graph->num_nodes > 0 ? graph->num_nodes : 0;
    for (int j = 0; j < graph->num_nodes; j++) {
        int inDegree = 0;
        for (int i = 0; i < graph->num_nodes; i++) {
            int c =graph->chokthu[i][j];
                inDegree = inDegree + c;
        }
        if (inDegree < minIn) {
            minIn = inDegree;
        }
    }
    return minIn;
}

int maxInDegree(graph_t *graph) {
    int maxIn = 0;
    
    for (int j = 0; j < graph->num_nodes; j++) {
        int inDegree = 0;
        for (int i = 0; i < graph->num_nodes; i++) {
            int c =graph->chokthu[i][j];
                inDegree = inDegree + c;
        }
        if (inDegree > maxIn) {
            maxIn = inDegree;
        }
    }
    return maxIn;
}

int minOutDegree(graph_t *graph) {
     int minOut = graph->num_nodes > 0 ? graph->num_nodes : 0;
    for (int i = 0; i < graph->num_nodes; i++) {
        int outDegree = 0;
        for (int j = 0; j < graph->num_nodes; j++) {
            int c =graph->chokthu[i][j];
                outDegree = outDegree + c;
        }
        if (outDegree < minOut) {
            minOut = outDegree;
        }
    }
    return minOut;
}

int maxOutDegree(graph_t *graph) {
    int maxOut = 0;
    for (int i = 0; i < graph->num_nodes; i++) {
        int outDegree = 0;
        for (int j = 0; j < graph->num_nodes; j++) {
            int c =graph->chokthu[i][j]; 
                outDegree = outDegree + c;
        }
        if (outDegree > maxOut) {
            maxOut = outDegree;
        }
    }
    return maxOut;
}
char g_name[257];
graph_t parse_graph(const char *filename) {
    FILE *mariche = fopen (filename, "r");
    if (mariche == NULL) {
        fprintf (stderr, "Unable to open the file :) \n");
        exit(1);
    }

    // char g_name[257];
    char s_name[259];
    char d_name[259];
    char temp;
   
    if (fscanf(mariche, "digraph %256s {", g_name) != 1) {
        fprintf(stderr, "Error parsing graph name\n");
        fclose(mariche);
        exit(1);
    }
    if (fscanf(mariche, "%c", &temp) != 1) {
        fclose(mariche);
        exit(1);
    }
    if (temp == '}') {
        printf("ye kya h");
        fclose(mariche);
        exit(1);
    }
    
    graph_t giraf = graph_init(g_name);
    while (1) {
        if ((fscanf(mariche, " %258[^-> ] -> %258[^; ];%*[^;\n]", s_name, d_name)) == EOF) {
        // if ((fscanf(mariche, " %256s -> %256s;", s_name, d_name)) == EOF) {
            fprintf (stderr, "Kuch nahi ho sakta...\n");
            fclose(mariche);
            exit(1);
        }
        if (strlen(s_name) > 256 || strlen(d_name) > 256) {
            fclose(mariche);
            exit(1);
        }
        if (s_name[0] == '}') break;
        if (strcmp(s_name, d_name) == 0) {
            addNode (&giraf, s_name);
        } else {
            addNode (&giraf, s_name);
            addNode (&giraf, d_name);
        }
        int sourceIndex = findNodeIndex(&giraf, s_name);
        int destinationIndex = findNodeIndex(&giraf, d_name);
        addEdge (&giraf, sourceIndex, destinationIndex);
    }

    fclose(mariche);
    return giraf;
}

void printGraph(const char *filename) {
    graph_t graph = parse_graph(filename);
    // printf("%s:\n", graph.name);
    printf("%s:\n", g_name);
                printf("- num nodes: %d\n", graph.num_nodes);
                int edgeCount = countEdges(&graph);
                printf("- num edges: %d\n", edgeCount);
                int minIn = minInDegree(&graph);
                int maxIn = maxInDegree(&graph);
                printf("- indegree: %d-%d\n", minIn, maxIn);
                int minOut = minOutDegree(&graph);
                int maxOut = maxOutDegree(&graph);
                printf("- outdegree: %d-%d\n", minOut, maxOut);
}