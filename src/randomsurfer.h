// random_surfer.h

#ifndef RANDOM_SURFER_H
#define RANDOM_SURFER_H

// Include necessary standard libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// Function prototypes
int num_outedges(graph_t *chiku, int h);
void faltu(graph_t *chiku, int h, int *arraybhai);
void random_surfer(int N, double P, const char *filename);

#endif // RANDOM_SURFER_H
