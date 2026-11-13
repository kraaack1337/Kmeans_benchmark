import numpy as np
import matplotlib.pyplot as plt
import os

def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    data_dir = os.path.join(script_dir, "..", "data")
    results_dir = os.path.join(script_dir, "..", "results")
    os.makedirs(results_dir, exist_ok=True)

    dataset_path = os.path.join(data_dir, "dataset1.txt")
    assignments_path = os.path.join(results_dir, "assignments.txt")
    centroids_path = os.path.join(results_dir, "centroids.txt")

    if not os.path.exists(assignments_path) or not os.path.exists(centroids_path):
        print("Error: Run your C++ program first to generate results!")
        return

    # Читаем данные
    X = np.loadtxt(dataset_path, skiprows=1)
    labels = np.loadtxt(assignments_path, dtype=int)
    centroids = np.loadtxt(centroids_path)

    # Рисуем
    plt.figure(figsize=(10, 8))
    plt.scatter(X[:, 0], X[:, 1], c=labels, cmap='viridis', s=10, alpha=0.6)
    plt.scatter(centroids[:, 0], centroids[:, 1], c='red', marker='X', s=200, edgecolors='black', linewidth=2)
    
    plt.title("K-Means C++ Results")
    plt.grid(True, linestyle='--', alpha=0.5)
    
    plot_path = os.path.join(results_dir, "result.png")
    plt.savefig(plot_path, dpi=300)
    print(f"Plot saved to {plot_path}")

if __name__ == "__main__":
    main()