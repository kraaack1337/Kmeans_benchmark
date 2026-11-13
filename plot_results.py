import numpy as np
import matplotlib.pyplot as plt
import os

def main():
    if not os.path.exists("assignments.txt") or not os.path.exists("centroids.txt"):
        print("Error: Run your C++ program first to generate assignments.txt and centroids.txt!")
        return

    # Читаем данные
    X = np.loadtxt("dataset.txt", skiprows=1) # Пропускаем строку с N и D
    labels = np.loadtxt("assignments.txt", dtype=int)
    centroids = np.loadtxt("centroids.txt")

    # Рисуем
    plt.figure(figsize=(10, 8))
    plt.scatter(X[:, 0], X[:, 1], c=labels, cmap='viridis', s=10, alpha=0.6)
    plt.scatter(centroids[:, 0], centroids[:, 1], c='red', marker='X', s=200, edgecolors='black', linewidth=2, label='Centroids')
    
    plt.title("K-Means C++ Results")
    plt.legend()
    plt.grid(True, linestyle='--', alpha=0.5)
    
    plt.savefig("result.png", dpi=300)
    print("Plot saved to result.png")

if __name__ == "__main__":
    main()