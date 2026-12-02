#pragma once

#include "matrix.hpp"
#include <cstddef>
#include <vector>
#include <iostream>

struct Kmeans_res{

    Matrix centroids;
    std::vector<size_t> assigments;
    size_t iter;
    TELEM distortion;

};

std::ostream& operator<<(std::ostream& os, const Kmeans_res& res);

Matrix init_kmeans_pp(const Matrix& X, size_t K, size_t seed = 1);

Matrix init_kmeans_pp_omp(const Matrix& X, size_t K, size_t seed = 1);

Kmeans_res LLoid_algorithm_scalar(const Matrix& X, size_t K, size_t I_max, TELEM eps, size_t seed = 1);

Kmeans_res LLoid_algorithm_omp(const Matrix& X, size_t K, size_t I_max, TELEM eps, size_t seed = 1);