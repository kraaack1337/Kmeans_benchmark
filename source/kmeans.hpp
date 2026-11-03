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

Kmeans_res LLoid_algorithm(const Matrix& X, size_t K, size_t I_max, TELEM eps);
