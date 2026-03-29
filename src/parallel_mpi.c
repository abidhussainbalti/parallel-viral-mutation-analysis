#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <mpi.h>

#define MAX_SEQ_LEN 30000
#define MAX_LINE    1024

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
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc != 3) {
        if (rank == 0)
            printf("Usage: %s <reference.fasta> <sequences.fasta>\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    char ref_seq[MAX_SEQ_LEN];
    int ref_len = 0;

    if (rank == 0) {
        ref_len = read_reference(argv[1], ref_seq);
        if (ref_len < 0) { MPI_Finalize(); return 1; }
        printf("Reference genome loaded: %d bases\n", ref_len);
    }

    MPI_Bcast(&ref_len, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(ref_seq, ref_len, MPI_CHAR, 0, MPI_COMM_WORLD);

    int total_sequences = 0;
    char **all_sequences = NULL;

    if (rank == 0) {
        FILE *f = fopen(argv[2], "r");
        if (!f) { fprintf(stderr, "Cannot open sequences\n"); MPI_Finalize(); return 1; }

        int capacity = 1000;
        all_sequences = malloc(capacity * sizeof(char*));
        char line[MAX_LINE];
        char cur_seq[MAX_SEQ_LEN];
        int cur_len = 0;

        while (fgets(line, MAX_LINE, f)) {
            if (line[0] == '>') {
                if (cur_len > 0) {
                    if (total_sequences >= capacity) {
                        capacity *= 2;
                        all_sequences = realloc(all_sequences, capacity * sizeof(char*));
                    }
                    all_sequences[total_sequences] = malloc(ref_len + 1);
                    memcpy(all_sequences[total_sequences], cur_seq, ref_len);
                    all_sequences[total_sequences][ref_len] = '\0';
                    total_sequences++;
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
            if (total_sequences >= capacity) {
                capacity *= 2;
                all_sequences = realloc(all_sequences, capacity * sizeof(char*));
            }
            all_sequences[total_sequences] = malloc(ref_len + 1);
            memcpy(all_sequences[total_sequences], cur_seq, ref_len);
            all_sequences[total_sequences][ref_len] = '\0';
            total_sequences++;
        }
        fclose(f);
        printf("Total sequences loaded: %d\n", total_sequences);
    }

    MPI_Bcast(&total_sequences, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int local_count = total_sequences / size;
    int remainder  = total_sequences % size;
    int local_start = rank * local_count + (rank < remainder ? rank : remainder);
    if (rank < remainder) local_count++;

    char *local_seqs = malloc(local_count * (ref_len + 1));

    if (rank == 0) {
        int i, r;
        for (i = 0; i < local_count; i++)
            memcpy(local_seqs + i * (ref_len + 1), all_sequences[i], ref_len + 1);
        for (r = 1; r < size; r++) {
            int r_count = total_sequences / size + (r < remainder ? 1 : 0);
            int r_start = r * (total_sequences / size) + (r < remainder ? r : remainder);
            char *send_buf = malloc(r_count * (ref_len + 1));
            for (i = 0; i < r_count; i++)
                memcpy(send_buf + i * (ref_len + 1), all_sequences[r_start + i], ref_len + 1);
            MPI_Send(send_buf, r_count * (ref_len + 1), MPI_CHAR, r, 0, MPI_COMM_WORLD);
            free(send_buf);
        }
        for (i = 0; i < total_sequences; i++) free(all_sequences[i]);
        free(all_sequences);
    } else {
        MPI_Recv(local_seqs, local_count * (ref_len + 1), MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double t_start = MPI_Wtime();

    long local_mutations[MAX_SEQ_LEN] = {0};
    int i, j;
    for (i = 0; i < local_count; i++) {
        char *seq = local_seqs + i * (ref_len + 1);
        for (j = 0; j < ref_len; j++)
            if (seq[j] != ref_seq[j])
                local_mutations[j]++;
    }

    long global_mutations[MAX_SEQ_LEN] = {0};
    MPI_Reduce(local_mutations, global_mutations, ref_len, MPI_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    MPI_Barrier(MPI_COMM_WORLD);
    double t_end = MPI_Wtime();
    double elapsed = t_end - t_start;

    if (rank == 0) {
        long total_mutations = 0;
        for (i = 0; i < ref_len; i++)
            total_mutations += global_mutations[i];
        printf("Sequences processed : %d\n", total_sequences);
        printf("Total mutations found: %ld\n", total_mutations);
        printf("Avg mutations/seq   : %.1f\n", (double)total_mutations / total_sequences);
        printf("Processes used      : %d\n", size);
        printf("Time (seconds)      : %.4f\n", elapsed);
    }

    free(local_seqs);
    MPI_Finalize();
    return 0;
}
