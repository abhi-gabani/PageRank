#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "randomsurfer.h"
void copyArray(double *source, double *destination, int size) {
        for (int i = 0; i < size; i++) {
            destination[i] = source[i];
        }
    }
    
void markov(int N, double P, char *filename) {
    
    graph_t graphy = parse_graph(filename);
    double prob_matrix[graphy.num_nodes][graphy.num_nodes];
    int totalnodes = graphy.num_nodes;
    for (int i=0; i<totalnodes; i++){
        for(int j=0; j<totalnodes; j++){
            if (num_outedges(&graphy, i)==0) {
                prob_matrix[i][j] = 1.0/totalnodes;
            }
            else {
                prob_matrix[i][j] = (P/(double)totalnodes) + (1.0-P)*((double)(graphy.chokthu[i][j])/(double)(num_outedges(&graphy, i)));
            }
        }
    }

    double bhaibhai [graphy.num_nodes];

    for (int i=0; i<totalnodes; i++){
        bhaibhai[i] = 1.0/(double)totalnodes;
    }

    double tmp_bhaibhai [graphy.num_nodes];


    while (N) {
        for (int i=0; i<totalnodes; i++){
            tmp_bhaibhai[i] = 0.0;
            for (int j=0; j<totalnodes; j++){
                tmp_bhaibhai[i] += bhaibhai[j]*prob_matrix[j][i];
            }
        }
        copyArray(tmp_bhaibhai, bhaibhai, totalnodes);
        N--;
    }
    for(int i=0; i<totalnodes; i++) {
        double pagerank = bhaibhai[i];
        printf("%s %.10f\n", graphy.nodes[i].name,pagerank );
    }
}