#include "kmeans.hpp"
#include <algorithm>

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

std::ostream& operator<<(std::ostream& os, const Kmeans_res& res) {

    os << "Converged in: " << res.iter << " iterations\n";
    os << "Distortion: " << res.distortion << "\n";
    os << "Centroids:" << res.centroids << "\n";
    os << "Assigments:" << '\n';

    for (size_t i = 0; i < res.assigments.size(); i++){

        os << "(x_" << i << " klast - " << res.assigments[i] << ")";

        if ((i + 1) % 5 == 0){
            os << '\n';
        }
    }
    return os;
}

Kmeans_res LLoid_algorithm(const Matrix& X, size_t K, size_t I_max, TELEM eps){

    size_t N = X.get_rows(); // кол-о точек(векторов) во множестве X
    size_t D = X.get_cols(); // размерность пространства (кол-о компонент в векторе(точке))

    Matrix centroids(K, X.get_cols()); //набор центроидов
    
    std::vector<size_t> assigments(N); // i-ый индекс - номер кластера, к которому принадлежит x_i элем

    Matrix new_centroids(K, D); // новые центры 
    std::vector<TELEM> count(K); // count[i] - кол-о точек в i-ом кластере

    std::vector<TELEM> dists(K); // массив расстояний до каждого из K центроидов

    size_t iter_res = I_max; //кол - о итераций, за который завершился алгоритм
    TELEM distortion = 0; //итоговая WCSS

    for (size_t i = 0; i < K; i++){ //первоначально центроиды - первые члены

        for( size_t j = 0 ; j < D; j++){

            centroids(i, j) = X(i, j);
        }
    }

    for (size_t iter = 0; iter < I_max; iter++){ //главный цикл алгоритма

        // зануляем перед новой итерацией
        std::fill(count.begin(), count.end(), 0);
        distortion = 0;
        new_centroids.zero();

        // распределение на кластеры
        for (size_t i = 0; i < N; i++){ // идем по точкам

            for (size_t k = 0; k < K; k++){ //идем по центроидам

                TELEM distanse = 0;

                for (size_t j = 0; j < D; j++){  //расстояние между x_i и каждым u_k

                    TELEM diff = (X(i, j) - centroids(k, j));
                    distanse +=  diff * diff;
                }

                dists[k] = distanse;
            
            }

            auto min_it = std::min_element(dists.begin(), dists.end()); 
            size_t best_k = min_it - dists.begin(); //находим индекс центроида, имеющего минимальное расстояние до x_i

            assigments[i] = best_k; //запоминаем номер кластера, к которому принадлежит
            distortion += *min_it; // считаем "WCSS" или "Distortion"
        
        }

        // обновление центроидов

        TELEM delta = 0; // разница суммы между новыми и старыми центроидами
        

        for (size_t i = 0; i < N; i ++){

           size_t k = assigments[i]; // k - индекс кластера, к которому принадлежит x_i точка
           count[k] += 1;

           for (size_t j = 0; j < D; j++){

            new_centroids(k, j) += X(i, j); // считаем суммы точек в каждом кластере
             
           }
        }

        for (size_t k = 0; k < K; k++){
            
            if (count[k] != 0){

                TELEM inv_count = (TELEM) 1 / count[k];
                for (size_t j = 0; j < D; j++){

                    new_centroids(k, j) *= inv_count;

                    TELEM difff = (new_centroids(k, j) - centroids(k, j));
                    delta += difff * difff;                    
                }
            }
            else {

                for (size_t j = 0; j < D; j++){
                    new_centroids(k, j) = centroids(k, j);
                }
            }
        }
        centroids = new_centroids;

        if (delta < eps){
            iter_res = iter + 1;
            break;
        }
    }

    Kmeans_res RESULT{centroids, assigments, iter_res, distortion};
    return  RESULT;
}