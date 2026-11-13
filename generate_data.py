import numpy as np
from sklearn.datasets import make_blobs

def main():
    N, D, K = 10000, 2, 5
    print(f"Generating {N} points in {D}D space with {K} clusters...")
    
    # Генерируем данные
    X, _ = make_blobs(n_samples=N, centers=K, n_features=D, random_state=42, cluster_std=1.5)
    
    # Сохраняем в файл: первая строка N и D, дальше сами координаты
    with open("dataset.txt", "w") as f:
        f.write(f"{N} {D}\n")
        np.savetxt(f, X, fmt="%.6f")
        
    print("Saved to dataset.txt")

if __name__ == "__main__":
    main()