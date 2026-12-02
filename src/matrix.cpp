#include "matrix.hpp"
#include <fstream>
#include <stdexcept>
#include "fstream"

Matrix::Matrix(uint64_t r, uint64_t c) : rows(r), cols(c), data(r * c) {} 


void Matrix::zero(){

    for (uint64_t i = 0; i < rows * cols; i++){
        data[i] = (TELEM)0;
    }
}

std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    
    for (uint64_t i = 0 ; i < m.rows * m.cols; i++){

        if (i % m.cols == 0){
            os << '\n';
        }
        os << m.data[i] << ' ';
    }

    return os;
}

 Matrix Matrix::load_matrix(const std::string &filename){ 

    std::fstream file(filename);

    if (!file.is_open()){
        throw std::runtime_error("Cannot open file:" + filename);
    }

    uint64_t N, D;

    file >> N; file >> D;

    Matrix res(N, D);

    for (uint64_t i = 0; i < N; i++){
        for (uint64_t j = 0; j < D; j++){
            file >> res(i, j);
        }
    }

    file.close();
    return res;
}

Matrix Matrix::load_binary(const std::string &filename){

    std::ifstream in(filename, std::ios::binary);

    if (!in){
        
        throw std::runtime_error("Cannot open binary file " + filename);
    }

    uint64_t r = 0, c = 0;

    in.read(reinterpret_cast<char*>(&r), sizeof(r)); // читаем кол-о строк
    in.read(reinterpret_cast<char*>(&c), sizeof(c)); // читаем кол-о стобцов

    Matrix res(r, c);

    size_t total_bytes = res.get_rows() * res.get_cols() * sizeof(TELEM);

    if (total_bytes > 0) {
        
        in.read(reinterpret_cast<char*>(&res(0, 0)), static_cast<std::streamsize>(total_bytes));
        if (!in) {
            throw std::runtime_error("Unexpected EOF in binary file: " + filename);
        }
    }

    return res;
}