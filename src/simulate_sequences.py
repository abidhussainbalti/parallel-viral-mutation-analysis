import random
import sys
import os

def read_reference(fasta_file):
    seq = ""
    with open(fasta_file, 'r') as f:
        for line in f:
            if not line.startswith('>'):
                seq += line.strip()
    return seq

def simulate_sequences(ref_seq, n_sequences, mutation_rate, output_file):
    bases = ['A', 'T', 'G', 'C']
    total_mutations = 0
    with open(output_file, 'w') as f:
        for i in range(n_sequences):
            seq = list(ref_seq)
            n_mutations = int(len(ref_seq) * mutation_rate)
            positions = random.sample(range(len(ref_seq)), n_mutations)
            for pos in positions:
                original = seq[pos]
                alternatives = [b for b in bases if b != original]
                seq[pos] = random.choice(alternatives)
            total_mutations += n_mutations
            f.write(f">Patient_{i+1}\n")
            seq_str = ''.join(seq)
            for j in range(0, len(seq_str), 60):
                f.write(seq_str[j:j+60] + "\n")
    print(f"Generated {n_sequences} sequences")
    print(f"Mutation rate: {mutation_rate*100}%")
    print(f"Avg mutations per sequence: {int(len(ref_seq) * mutation_rate)}")
    print(f"Output: {output_file}")

if __name__ == "__main__":
    if len(sys.argv) != 4:
        print("Usage: python3 simulate_sequences.py <n_sequences> <mutation_rate> <output_file>")
        print("Example: python3 simulate_sequences.py 1000 0.001 ../data/simulated/sequences_1000.fasta")
        sys.exit(1)
    ref_file = "../data/reference/NC_045512.2.fasta"
    n = int(sys.argv[1])
    rate = float(sys.argv[2])
    out = sys.argv[3]
    random.seed(42)
    ref = read_reference(ref_file)
    print(f"Reference genome loaded: {len(ref)} bases")
    simulate_sequences(ref, n, rate, out)
