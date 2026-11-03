#pragma once

#include <cstddef>
#include <vector>
#include <iostream>

using TELEM = double;

class Matrix {
    size_t rows;
    size_t cols;
    std::vector<TELEM> data; // (i,j) ~ i * cols + j

public:
    Matrix(size_t r, size_t c);

    size_t get_rows() const;
    size_t get_cols() const;

    const TELEM* row(size_t r) const;
    TELEM* row(size_t r);

    TELEM& operator()(size_t r, size_t c);
    const TELEM& operator()(size_t r, size_t c) const;

    void zero();

    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
};

struct Kmeans_res {
    Matrix centroids;
    std::vector<size_t> assigments;
    size_t iter;
    TELEM distortion;
};

std::ostream& operator<<(std::ostream& os, const Kmeans_res& res);

Kmeans_res LLoid_algorithm(const Matrix& X, size_t K, size_t I_max, TELEM eps);