

#ifndef MARKOV_H
#define MARKOV_H

// Include necessary standard libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"


// Function prototypes
int num_outedges(graph_t *chiku, int h);
void faltu(graph_t *chiku, int h, int *arraybhai);
void markov(int N, double P, char *filename);

#endif 