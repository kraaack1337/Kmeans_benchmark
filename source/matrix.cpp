#include "matrix.hpp"

Matrix::Matrix(size_t r, size_t c) : rows(r), cols(c), data(r * c) {} 

size_t Matrix::get_rows() const { return rows;}

size_t Matrix::get_cols() const {return  cols;}

const TELEM* Matrix::row(size_t r) const { return &data[r * cols];}

TELEM* Matrix::row(size_t r)  {return  &data[r * cols];}

TELEM& Matrix::operator()(size_t r, size_t c){

    return data[r * cols + c];
}

const TELEM& Matrix::operator()(size_t r, size_t c) const {

    return data[r * cols + c];
}

void Matrix::zero(){

    for (size_t i = 0; i < rows * cols; i++){
        data[i] = (TELEM)0;
    }
}

std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    
    for (size_t i = 0 ; i < m.rows * m.cols; i++){

        if (i % m.cols == 0){
            os << '\n';
        }
        os << m.data[i] << ' ';
    }

    return os;
}
