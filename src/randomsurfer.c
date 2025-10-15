#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "parser.h"
#include "utils.h"

int num_outedges (graph_t *graphh, int h) {
    int numn = graphh->num_nodes;
    int accumulator = 0;
    for (int i =0 ; i<numn; i++) {
        int c = graphh->chokthu[h][i];
        accumulator = accumulator + c;
    }
    return accumulator;
}
void linkarray (graph_t *graphh, int h, int *arraybhai ) {
    int index = 0;
    for (int i=0; i<graphh->num_nodes; i++) {
        if (graphh->chokthu[h][i]>0) {
            int cho = graphh->chokthu[h][i];
            for (int j=0; j<cho; j++) {
                arraybhai[index] = i;
                index += 1;
            }
        }
    }
}

void random_surfer(int N, double P, const char *filename){
    
    graph_t lodu = parse_graph(filename);
    int num_nodes = lodu.num_nodes;
    if (num_nodes==0) {
        exit(0);
    }
    int hal = randu(num_nodes);
    // int *visit_count = (int *)calloc(lodu.num_nodes, sizeof(int));
    int visit_count[num_nodes];
    memset(visit_count, 0, sizeof(visit_count)); 


    for (int i=0; i<N; i++) {
        if (randu(101)/100.0 < P) {
            hal = randu(num_nodes);
            visit_count[hal]++;
        } else {
            // int next = randu(num_nodes-1);
            if (num_outedges(&lodu, hal)==0) {
                hal = randu(num_nodes);
                visit_count[hal]++;
            } else {
                int links = num_outedges(&lodu, hal);
                int arraybhai[links];
                linkarray(&lodu, hal, arraybhai);
                int random = randu(links);
                hal = arraybhai[random];
                visit_count[hal]++;
            }
        }

    }

    for(int i=0; i<num_nodes; i++) {
        double pagerank = (double)visit_count[i]/(double)N;
        printf("%s  %.10f\n", lodu.nodes[i].name,pagerank );
    }
}