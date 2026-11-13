#include "source/kmeans.hpp"
#include "source/matrix.hpp"
#include <chrono>
#include <cstddef>
#include <fstream>

#define K 6
#define I_MAX 50
#define EPS 0.00001

int main(){

    Matrix X = Matrix::load_matrix("../dataset.txt");
    
    auto start = std::chrono::high_resolution_clock::now();

    Kmeans_res RESULT = LLoid_algorithm(X, K, I_MAX, (TELEM)EPS );

    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> finally = end - start;

    std::cout << "Time:" << finally.count() << '\n';
    std::cout << RESULT;

    std::ofstream out_labels("../assignments.txt");

    for (auto ind: RESULT.assigments){
        out_labels << ind << '\n';
    }

    std::ofstream out_centroids("../centroids.txt");
    for (size_t i = 0; i < RESULT.centroids.get_rows(); i++){

        for (size_t j = 0; j < RESULT.centroids.get_cols(); j++){
            out_centroids << RESULT.centroids(i,j) << " ";

        }
        out_centroids << '\n';
    }
    return 0;
}