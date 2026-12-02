#pragma once
#include <stdint.h>
#include <cstddef>
#include <string_view>
#include <vector>
#include <ostream>


using TELEM = float;
class Matrix{

    uint64_t rows;
    uint64_t cols;

    std::vector<TELEM> data; // (i,j) ~ i * cols + j

    public:

    Matrix(uint64_t r, uint64_t c); 

    uint64_t get_rows() const { return rows;}

    uint64_t get_cols() const {return  cols;}


    TELEM& operator()(uint64_t r, uint64_t c){

        return data[r * cols + c];
    }

    const TELEM& operator()(uint64_t r, uint64_t c) const {

        return data[r * cols + c];
       
    }
    void zero();

    static Matrix load_matrix(const std::string& filename);
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);

    static Matrix load_binary(const std::string& filename);
};
