import numpy as np
from sklearn.datasets import make_blobs
import os



def generate_dataset(filename, N, D, K, cl_std):

    X, _ = make_blobs(n_samples=N, centers=K, n_features=D, cluster_std=1.5)

    with open(filename, "w") as f:
        f.write(f"{N} {D}\n")
        np.savetxt(f, X, fmt="%.6f")

    print(f'Generated {filename}, N - {N}, D - {D}, K - {K}')

def main():
    # Вычисляем абсолютные пути
    script_dir = os.path.dirname(os.path.abspath(__file__))
    data_dir = os.path.join(script_dir, "..", "data")
    
    
    generate_dataset(os.path.join(data_dir, "dataset1.txt"), 10_000, 2, 5, 1.5)  #стандартное отклонение кластера
    
    generate_dataset(os.path.join(data_dir, "dataset2.txt"), 10_000, 8, 5, 1.5)
    
    generate_dataset(os.path.join(data_dir, "dataset3.txt"), 1_000, 1_000, 5, 1.5)
    
    #generate_dataset(os.path.join(data_dir, "dataset4.txt"), 10_000, 10_000, 5, 1.5)
    
    

if __name__ == "__main__":
    main()