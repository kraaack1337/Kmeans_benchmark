import numpy as np
from sklearn.datasets import make_blobs
import os



def generate_dataset(filename, N, D, K, cl_std):

    X, _ = make_blobs(n_samples=N, centers=K, n_features=D, cluster_std=1.5)

    with open(filename, "w") as f:
        f.write(f"{N} {D}\n")
        np.savetxt(f, X, fmt="%.6f")

    print(f'Generated {filename}, N - {N}, D - {D}, K - {K}')

def save_binary(filename, N, D, K, cl_std):

    X, _ = make_blobs(n_samples=N, centers=K, n_features=D, cluster_std=1.5)

    X_f32 = np.ascontiguousarray(X, dtype=np.float32)
    header = np.array([X_f32.shape[0], X_f32.shape[1]], dtype=np.uint64)

    with open(filename, "wb") as f:
        header.tofile(f)
        X_f32.tofile(f)

    print(f"Saved {filename}: {X_f32.shape[0]} x {X_f32.shape[1]} ({X_f32.nbytes / 1024**2:.2f} MiB)")


def save_binary_chunked(filename, N, D, K, cl_std, chunk_size=500_000, seed=1):
    rng = np.random.default_rng(seed)

    # 1. Генерируем K истинных центроидов сразу в float32
    centers = rng.uniform(-10.0, 10.0, size=(K, D)).astype(np.float32)

    with open(filename, "wb") as f:
        # 2. Пишем 16-байтный заголовок (N, D)
        header = np.array([N, D], dtype=np.uint64)
        header.tofile(f)

        # 3. Генерируем и сбрасываем на диск по chunk_size строк
        written = 0
        while written < N:
            cur = min(chunk_size, N - written)
            labels = rng.integers(0, K, size=cur)
            noise = rng.standard_normal(size=(cur, D), dtype=np.float32) * np.float32(cl_std)
            chunk = centers[labels] + noise
            chunk = centers[labels] + noise
            chunk.tofile(f)
            written += cur

    total_gib = (16 + N * D * 4) / (1024**3)
    print(f"Saved {filename}: {N} x {D} ({total_gib:.2f} GiB)")


def main():
    # Вычисляем абсолютные пути
    script_dir = os.path.dirname(os.path.abspath(__file__))
    data_dir = os.path.join(script_dir, "..", "data")
    
    
    #generate_dataset(os.path.join(data_dir, "dataset1.txt"), 10_000, 2, 5, 1.5)  
    
    #generate_dataset(os.path.join(data_dir, "dataset2.txt"), 10_000, 8, 5, 1.5)
    
    #generate_dataset(os.path.join(data_dir, "dataset3.txt"), 10_000, 10_000, 5, 1.5)
    
    save_binary_chunked(os.path.join(data_dir, "dataset4.bin"), 40_000_000, 100, 5, 1.5)
    
    

if __name__ == "__main__":
    main()