#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>

#include "utils.h"
#include "parser.h"
#include "randomsurfer.h"
#include "markov.h"

int main(int argc, char *const *argv) {
    int opt;
    int N = 0;
    double P = 0.10; // Default 10%
    char *filename = NULL;
    int sats = 0;
    int r = 0;
    int m = 0;

    // initialize the random number generator
    rand_init();

    while ((opt = getopt(argc, argv, "hr:m:sp:")) != -1) {
        switch (opt) {
            case 'h':
                if (argc>2) {
                    printf("multiple args provided\n");
                    return 1;
                }
                printf("Usage: ./pagerank [OPTIONS]... [FILENAME]\n");
                printf("Perform pagerank computations for a given file in the DOT format\n");
                printf("\n");
                printf("  -h           Print a brief overview of the available command line parameters\n");
                printf("  -r N         Simulate N steps of the random surfer and output the result\n");
                printf("  -m N         Simulate N steps of the Markov chain and output the result\n");
                printf("  -s           Compute and print the statistics of the graph\n");
                printf("  -p P         Set the parameter p to P%% (Default: P = 10)\n");
                return 0;
            case 'r':
                if (optarg) {
                    N = atoi(optarg);
                    r = 1;
                } else {
                    fprintf(stderr, "Option -r requires an argument.\n");
                    return 1;
                }
                break;
            case 'm':
                if (optarg) {
                    N = atoi(optarg);
                    m = 1;
                } else {
                    fprintf(stderr, "Option -m requires an argument.\n");
                    return 1;
                }
                break;
            case 's':
                sats = 1;
                break;
            case 'p':
                if (optarg) {
                    P = atof(optarg) / 100.0;
                    if (P<0.0 || P>1.0){
                        printf("invalid probability\n");
                        return 1;
                    }
                } else {
                    fprintf(stderr, "Option -p requires an argument.\n");
                    return 1;
                }
                break;
            default:
                fprintf(stderr, "Unknown option '-%c'\n", optopt);
                return 1;
        }
    }

    if (optind < argc) {
        filename = argv[optind];
    }

    if (filename == NULL) {
        fprintf(stderr, "No filename specified.\n");
        return 1;
    }

    if (N > 0) {
        if (sats==0 && m==0 && r==1) {
            random_surfer(N, P, filename);
        } else if (sats==0 && m==1 && r==0) {
            markov(N, P, filename);
        } else {
            printf("multiple args provided\n");
                    return 1;
        }
    } else if (sats==1 && m==0 && r==0) {
        printGraph(filename);
    } else {
        fprintf(stderr, "invalid or no N provided\n");
        return 1;
    }

    return 0;
}
