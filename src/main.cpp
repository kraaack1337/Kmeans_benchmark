#include "kmeans.hpp"
#include "matrix.hpp"
#include <chrono>
#include <fstream>


#define I_MAX 500
#define EPS 0.000001

void run_benchmark(const std::string& filename, uint64_t K, uint64_t seed = 1, bool save_results = false) {

    Matrix X = Matrix::load_binary(filename);
    std::cout << "Loaded: " << X.get_rows() << " x " << X.get_cols() << "\n";
    
    // Замер Scalar
    
    /*
    auto t1 = std::chrono::high_resolution_clock::now();
    Kmeans_res res_scalar = LLoid_algorithm_scalar(X, K, I_MAX, (TELEM)EPS, seed);
    auto t2 = std::chrono::high_resolution_clock::now();
    double time_scalar = std::chrono::duration<double>(t2 - t1).count();
    */

    // Замер Parallel + SIMD 
    auto t3 = std::chrono::high_resolution_clock::now();
    Kmeans_res res_omp = LLoid_algorithm_omp(X, K, I_MAX, (TELEM)EPS, seed);
    auto t4 = std::chrono::high_resolution_clock::now();
    double time_omp = std::chrono::duration<double>(t4 - t3).count();


    /* std::cout << "Scalar : " << time_scalar << " s | iter: " << res_scalar.iter
              << " | distortion: " << res_scalar.distortion << "\n";
    */

    std::cout << "OMP    : " << time_omp    << " s | iter: " << res_omp.iter
              << " | distortion: " << res_omp.distortion << "\n";
    
    /*
    std::cout << "Speedup: " << (time_scalar / time_omp) << "x" << "\n";
    */

    if (save_results) {
        std::ofstream out_labels("../results/assignments.txt");
        for (uint64_t ind : res_omp.assigments) {
            out_labels << ind << '\n';
        }
        std::ofstream out_centroids("../results/centroids.txt");
        for (uint64_t i = 0; i < res_omp.centroids.get_rows(); i++) {
            for (uint64_t j = 0; j < res_omp.centroids.get_cols(); j++) {
                out_centroids << res_omp.centroids(i, j) << " ";
            }
            out_centroids << '\n';
        }
    }
}

int main() {

    //run_benchmark("../data/dataset1.txt", 5,1,true);                          
    run_benchmark("../data/dataset4.bin", 5);

  return 0;
}