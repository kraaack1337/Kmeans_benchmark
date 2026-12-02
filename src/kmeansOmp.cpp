#include "kmeans.hpp"
#include "matrix.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>
#include <omp.h>
#include <random>


std::ostream& operator<<(std::ostream& os, const Kmeans_res& res) {

    os << "Converged in: " << res.iter << " iterations\n";
    os << "Distortion: " << res.distortion << "\n";
   /* os << "Centroids:" << res.centroids << "\n";
    os << "Assigments:" << '\n';

    for (uint64_t i = 0; i < NUMBER_PRINTABLE; i++){

        os << "(x_" << i << " klast - " << res.assigments[i] << ")";

        if ((i + 1) % 5 == 0){
            os << '\n';
        }
    }
    
    */
    return os;
}

Matrix init_kmeans_pp_omp(const Matrix &X, uint64_t K, uint64_t seed){

    uint64_t N = X.get_rows();
    uint64_t D = X.get_cols();

    Matrix centroids(K, D);

    std::vector<TELEM> min_dist(N, std::numeric_limits<TELEM>::max());

    std::mt19937 gen(seed);
    std::uniform_int_distribution<uint64_t> diap(0, N - 1); // создаем равномерное распределение, чтобы выбрать первую точку
    
    uint64_t f_ind = diap(gen);

    for (uint64_t j = 0; j < D; j++ ){

        centroids(0, j) = X(f_ind, j); 
    }

    for (uint64_t k = 1; k < K; k++){ // главный цикл алгоритма

        double total_sum = 0.0;

        // заполняем D(x) (min_dist)
        #pragma omp parallel for reduction(+:total_sum)
        for (uint64_t i = 0; i < N; i++){
            
            TELEM distanse = 0.0;

            for (uint64_t j = 0; j < D; j++){ // векторизован компилятором

                TELEM diff = X(i, j) - centroids(k - 1, j);
                distanse += diff * diff;
            }

            if (min_dist[i] > distanse){

                min_dist[i] = distanse;
            }          

            total_sum += min_dist[i];  
        }


        // русская рулетка
        if (total_sum > 0.0){

            std::uniform_real_distribution<double> diapp(0.0, total_sum); 
            double  r = diapp(gen); // берем рандомное значение из [0, total_sum]

            uint64_t choosen_ind = N - 1; // на всякий
            double sum_probability = 0.0;
            
            for (uint64_t i = 0; i < N; i++){

                sum_probability += min_dist[i];

                if (sum_probability > r){ // нашли минимальный индекс, при котором превышаем сл. величину r

                    choosen_ind = i;
                    break;
                }
            }

            for (uint64_t j = 0; j < D; j++){

                centroids(k, j) = X(choosen_ind, j);
            }
        }

        else if (total_sum == 0.0){ // случай, когда все точки уже совпали с центроидами

            // выбираем рандом точку 

            uint64_t l_ind = diap(gen);

            for (uint64_t j = 0; j < D; j++ ){

                centroids(k, j) = X(l_ind, j); 
            }

        }
    }

    return  centroids;
}

Kmeans_res LLoid_algorithm_omp(const Matrix& X, uint64_t K, uint64_t I_max, TELEM eps, uint64_t seed){

    uint64_t N = X.get_rows(); // кол-о точек(векторов) во множестве X
    uint64_t D = X.get_cols(); // размерность пространства (кол-о компонент в векторе(точке))

    Matrix centroids = init_kmeans_pp_omp(X, K, seed); //набор центроидов
    
    std::vector<uint64_t> assigments(N); // i-ый индекс - номер кластера, к которому принадлежит x_i элем

    Matrix new_centroids(K, D); // новые центры 
    std::vector<uint64_t> count(K); // count[i] - кол-о точек в i-ом кластере

    uint64_t iter_res = I_max; //кол - о итераций, за который завершился алгоритм
    TELEM distortion = 0; //итоговая WCSS


    for (uint64_t iter = 0; iter < I_max; iter++){ //главный цикл алгоритма

        // зануляем перед новой итерацией
        std::fill(count.begin(), count.end(), 0);
        distortion = 0;
        new_centroids.zero();

        // распределение на кластеры
        #pragma omp parallel for reduction(+:distortion)
        for (uint64_t i = 0; i < N; i++){ // идем по точкам

            TELEM min_dist = std::numeric_limits<TELEM>::max();
            uint64_t best_k = 0;

            
            for (uint64_t k = 0; k < K; k++){ //идем по центроидам

                TELEM distanse = 0;
                
                
                for (uint64_t j = 0; j < D; j++){  //расстояние между x_i и каждым u_k

                    TELEM diff = (X(i, j) - centroids(k, j));
                    distanse +=  diff * diff;
                }

                if (distanse < min_dist){ //находим минимальное расстояние и запоминаем индекс центроида

                    min_dist = distanse;
                    best_k = k;
                }
            
            }

            assigments[i] = best_k; //запоминаем номер кластера, к которому принадлежит x_i
            distortion += min_dist; // считаем "WCSS" или "Distortion"
        
        }

        // обновление центроидов

        TELEM delta = 0; // разница суммы между новыми и старыми центроидами
        

        for (uint64_t i = 0; i < N; i ++){

           uint64_t k = assigments[i]; // k - индекс кластера, к которому принадлежит x_i точка
           count[k] += 1;

           for (uint64_t j = 0; j < D; j++){

            new_centroids(k, j) += X(i, j); // считаем суммы точек в каждом кластере
             
           }
        }

        for (uint64_t k = 0; k < K; k++){ 
            
            if (count[k] != 0){

                TELEM inv_count = (TELEM) 1 / count[k];
                for (uint64_t j = 0; j < D; j++){

                    new_centroids(k, j) *= inv_count;

                    TELEM difff = (new_centroids(k, j) - centroids(k, j));
                    delta += difff * difff;                    
                }
            }
            else {

                for (uint64_t j = 0; j < D; j++){
                    new_centroids(k, j) = centroids(k, j); 
                }
            }
        }

        std::swap(centroids, new_centroids); //работает правило 0, а для std::vector существует глубокое копирование

        if (delta < eps){
            iter_res = iter + 1;
            break;
        }
    }

    Kmeans_res RESULT{centroids, assigments, iter_res, distortion};
    return  RESULT;
}
