#pragma once

#include <cstddef>
#include <vector>
#include <ostream>
#include "fstream"

using TELEM = double;
class Matrix{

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

    static Matrix load_matrix(const std::string& filename);
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
};
