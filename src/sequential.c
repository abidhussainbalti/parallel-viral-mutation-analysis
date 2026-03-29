#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define MAX_SEQ_LEN 30000
#define MAX_LINE 1024

int read_reference(const char *filename, char *ref_seq) {
    FILE *f = fopen(filename, "r");
    if (!f) { fprintf(stderr, "Cannot open reference: %s\n", filename); return -1; }
    char line[MAX_LINE];
    int len = 0;
    while (fgets(line, MAX_LINE, f)) {
        if (line[0] == '>') continue;
        int l = strlen(line);
        if (line[l-1] == '\n') line[--l] = '\0';
        memcpy(ref_seq + len, line, l);
        len += l;
    }
    fclose(f);
    return len;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <reference.fasta> <sequences.fasta>\n", argv[0]);
        return 1;
    }

    char ref_seq[MAX_SEQ_LEN];
    int ref_len = read_reference(argv[1], ref_seq);
    if (ref_len < 0) return 1;
    printf("Reference genome loaded: %d bases\n", ref_len);

    FILE *f = fopen(argv[2], "r");
    if (!f) { fprintf(stderr, "Cannot open sequences: %s\n", argv[2]); return 1; }

    long mutation_counts[MAX_SEQ_LEN] = {0};
    char line[MAX_LINE];
    char cur_seq[MAX_SEQ_LEN];
    int cur_len = 0;
    int n_sequences = 0;
    int i;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    while (fgets(line, MAX_LINE, f)) {
        if (line[0] == '>') {
            if (cur_len > 0) {
                for (i = 0; i < ref_len && i < cur_len; i++)
                    if (cur_seq[i] != ref_seq[i])
                        mutation_counts[i]++;
                n_sequences++;
                cur_len = 0;
            }
        } else {
            int l = strlen(line);
            if (line[l-1] == '\n') line[--l] = '\0';
            memcpy(cur_seq + cur_len, line, l);
            cur_len += l;
        }
    }
    if (cur_len > 0) {
        for (i = 0; i < ref_len && i < cur_len; i++)
            if (cur_seq[i] != ref_seq[i])
                mutation_counts[i]++;
        n_sequences++;
    }
    fclose(f);

    gettimeofday(&end, NULL);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;

    long total_mutations = 0;
    for (i = 0; i < ref_len; i++)
        total_mutations += mutation_counts[i];

    printf("Sequences processed : %d\n", n_sequences);
    printf("Total mutations found: %ld\n", total_mutations);
    printf("Avg mutations/seq   : %.1f\n", (double)total_mutations / n_sequences);
    printf("Time (seconds)      : %.4f\n", elapsed);

    return 0;
}
