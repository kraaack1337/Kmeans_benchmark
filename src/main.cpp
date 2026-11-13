#include "kmeans.hpp"
#include "matrix.hpp"
#include <chrono>
#include <cstddef>
#include <fstream>


#define I_MAX 500
#define EPS 0.000001

void run_test(const std::string& filename, size_t K){

  std::cout << "Run test" << filename << '\n';

  Matrix X = Matrix::load_matrix(filename);

  auto start = std::chrono::high_resolution_clock::now();

  Kmeans_res RESULT = LLoid_algorithm(X, K, I_MAX, (TELEM)EPS);

  auto end = std::chrono::high_resolution_clock::now();

  std::chrono::duration<double> finally = end - start;

  std::cout << "Time:" << finally.count() << '\n';
  std::cout << RESULT << '\n';

  std::ofstream out_labels("../results/assignments.txt");

  for (auto ind : RESULT.assigments) {
    out_labels << ind << '\n';
  }

  std::ofstream out_centroids("../results/centroids.txt");
  for (size_t i = 0; i < RESULT.centroids.get_rows(); i++) {

    for (size_t j = 0; j < RESULT.centroids.get_cols(); j++) {
      out_centroids << RESULT.centroids(i, j) << " ";
    }
    out_centroids << '\n';
  }
}

int main() {


  run_test("../data/dataset2.txt", 5);
  run_test("../data/dataset3.txt", 5);
  //run_test("../data/dataset4.txt", 5);
  run_test("../data/dataset1.txt", 5);

  return 0;
}