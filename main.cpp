#include <iostream>
#include <pthread.h>
#include <cmath>
#include <cstdlib>

#define eps 1e-16

struct Args{
    int tid;
    int p;
    int n;
    int indx;
    int size;
    double *arr;
    double sum;
    int j_left;
    int j_right;
    bool flag_in;
};

template<typename T>
void sinc(int p, T* arr, int n){
    static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;
    static pthread_cond_t c_in = PTHREAD_COND_INITIALIZER;
    static pthread_cond_t c_out = PTHREAD_COND_INITIALIZER;
    static int t_in = 0;
    static int t_out = 0;
    static T* result = nullptr;

    if(p <= 1){
        return;
    }

    pthread_mutex_lock(&mtx);

    if(result == nullptr){
        result = arr;
    }
    else{
        for(int i = 0; i < n; i++){
            result += arr[i];
        }
    }
    t_in++;

    if(t_in < p){
        while(t_in < p){
            pthread_cond_wait(&c_in, &mtx);
        }
    }
    else{
        t_out = 0;
        pthread_cond_broadcast(&c_in);
    }

    if(result != nullptr){
        for(int i = 0; i < n; i++){
            arr[i] = result[i];
        }
    }
    else{
        result = nullptr;
    }

    t_out++;

    if(t_out < p){
        while(t_out < p){
            pthread_cond_wait(&c_out, &mtx);
        }
    }
    else{
        t_in = 0;
        pthread_cond_broadcast(&c_out);
    }

    pthread_mutex_unlock(&mtx);

    return;

}
 



void* func(void* args){
    Args* tmp = (Args*)args;
    double *a = tmp->arr;
    int n = tmp->n;
    int p = tmp->p;
    int k_from = tmp->indx;
    int k_to = tmp->indx + tmp->size;
    int size = tmp->size;
    sinc<int>(p, NULL, 0);
    if(p > 1){
        if(tmp->tid == 0){
            double last_last, last, cur;
            int i = k_to - 1;
            double sum = 0;
            bool flag;
            int j_begin = -1, j_end = -1;
            if(size > 1){
                if(std::fabs(a[i] * a[i] - a[i - 1] * a[i + 1]) < eps){
                    for(int k = i + 1; k < n - 1; k++){
                        if(std::fabs(a[k] * a[k] - a[k - 1] * a[k + 1]) > eps){
                            j_end = k;
                            sum += a[k];
                            break;
                        }
                    }

                    for(int k = i - 1; k > 0; k--){
                        if(std::fabs(a[k] * a[k] - a[k - 1] * a[k + 1]) > eps){
                            j_begin = k;
                            sum += a[k];
                            break;
                        }
                    }
                    sum /= 2;
                }
            }   
            sinc<int>(p, NULL, 0);

            if(j_begin > - 1){
                if(k_to == j_end){
                    for(int k = j_begin; k < k_to + 1; k++){
                        a[k] = sum;
                    }
                }
                else{
                    for(int k = j_begin; k < k_to; k++){
                        a[k] = sum;
                    }
                }
                k_to = j_begin;
            }
        }
        else if(tmp->tid == p - 1){
            double last_last, last, cur;
            int i = k_from;
            double sum = 0;
            bool flag;
            int j_begin = -1, j_end = -1;
            if(size > 1){
                if(std::fabs(a[i] * a[i] - a[i - 1] * a[i + 1]) < eps){
                    for(int k = i + 1; k < n - 1; k++){
                        if(std::fabs(a[k] * a[k] - a[k - 1] * a[k + 1]) > eps){
                            j_end = k;
                            sum += a[k];
                            break;
                        }
                    }

                    for(int k = i - 1; k > 0; k--){
                        if(std::fabs(a[k] * a[k] - a[k - 1] * a[k + 1]) > eps){
                            j_begin = k;
                            sum += a[k];
                            break;
                        }
                    }
                    sum /= 2;
                    flag = true;
                }
                else{
                    flag = false;
                }
            }
            sinc<int>(p, NULL, 0);
            // int min = j_end < k_to - 1 ? j_end : k_to - 1;

            if(j_end > -1){
                if(j_begin + 1 == k_from){
                    for(int k = j_end; k >= k_from - 1; k--){
                        a[k] = sum;
                    }
                }
                else{
                    for(int k = j_end; k >= k_from; k--){
                        a[k] = sum;
                    }
                }
                k_from = j_end + 1;
            }
        }
        else{
            int i1 = k_from;
            int i2 = k_to - 1;
            double sum = 0;
            int j1_begin = -1, j2_begin = -1, j1_end = -1, j2_end = -1;
            double sum_left = 0;
            double sum_right = 0;
            bool flag;
            if(size > 0){
                if(std::fabs(a[i1] * a[i1] - a[i1 - 1] * a[i1 + 1]) < eps){
                    for(int k = i1 - 1; k > 0; k--){
                        if(std::fabs(a[k] * a[k] - a[k - 1] * a[k + 1]) > eps){
                            j1_begin = k;
                            sum_left += a[k];
                            break;
                        }
                    }
                    
                    for(int k = i1 + 1; k < n - 1; k++){
                        if(std::fabs(a[k] * a[k] - a[k - 1] * a[k + 1]) > eps){
                            j1_end = k;
                            sum_left += a[k];
                            break;
                        }
                    }
                    sum_left /= 2;
                }

                if(std::fabs(a[i2] * a[i2] - a[i2 - 1] * a[i2 + 1]) < eps){
                    for(int k = i2 - 1; k > 0; k--){
                        if(std::fabs(a[k] * a[k] - a[k + 1] * a[k - 1]) > eps){
                            j2_begin = k;
                            sum_right += a[k];
                            break;
                        }
                    }

                    for(int k = i2 + 1; k < n - 1; k++){
                        if(std::fabs(a[k] * a[k] - a[k + 1] * a[k - 1]) > eps){
                            j2_end = k;
                            sum_right += a[k];
                            break;
                        }
                    }
                    sum_right /= 2;
                }
            }

            sinc<int>(p, NULL, 0);

            int min1 = j1_end < k_to - 1 ? j1_end : k_to - 1;
            int min2 = j2_begin < k_from ? k_from : j2_begin;
            if(j1_end > -1){
                if(j1_begin + 1 == k_from){
                    for(int k = k_from - 1; k <= min1; k++){
                        a[k] = sum_left;
                    }
                }
                else{
                    for(int k = k_from; k <= min1; k++){
                        a[k] = sum_left;
                    }
                }
                k_from = j1_end + 1;
            }
            if(j2_begin > -1){
                if(j2_end == k_to){
                    for(int k = k_to; k >= min2; k--){
                        a[k] = sum_right;
                    }
                }
                else{
                    for(int k = k_to - 1; k >= min2; k--){
                        a[k] = sum_right;
                    }
                }

                k_to = j2_begin;
            }
        }
    }



    //sinc<int>(p, NULL, 0);
    size = 0;
    double last_last, last, cur;
    int k1 = -1;
    int k2 = -1;
    bool fl = false;
    for(int i = k_from; i < k_to; i++){
        if(size == 0){
            cur = a[i];
        }
        else if(size == 1){
            last = cur;
            cur = a[i];
        }
        else{
            last_last = last;
            last = cur;
            cur = a[i];
            if(std::fabs(last * last - last_last * cur) < eps && !fl){
                fl = true;
                k1 = i - 2;
            }
            else if(std::fabs(last * last - last_last * cur) > eps && fl){
                fl = false;
                k2 = i - 1;
            }
        }

        if(k1 > -1 && k2 > -1){
            double sum = a[k1] + a[k2];
            sum /= 2;
            for(int j = k1; j <= k2; j++){
                a[j] = sum;
            }
            k1 = -1;
            k2 = -1;
        }
        else if(k1 > -1 && i == k_to - 1){
            double sum = a[k1] + a[k_to - 1];
            sum /= 2;
            for(int j = k1; j < k_to; j++){
                a[j] = sum;
            }
        }
        size++;
    }
    return NULL;
}


int main(int argc, char* argv[]){
    int p = atoi(argv[1]) - 1;
    int n = atoi(argv[2]);
    FILE* fin;
    char* filename = argv[3];
    fin = fopen(filename, "r");
    double* arr = (double*)malloc(n * sizeof(double));
    for(int i = 0; i < n; i++){
        fscanf(fin, "%lf", arr + i);
    }    
    pthread_t *th = (pthread_t*)malloc(p * sizeof(pthread_t));
    Args *args = (Args*)malloc(n * sizeof(Args));
    int m1 = n % p;
    int m2 = n / p;
    int size1 = m2 + 1;
    int size2 = m2;
    for(int i = 0; i < m1; i++){
        args[i].n = n;
        args[i].p = p;
        args[i].tid = i;
        args[i].indx = i * size1;
        args[i].size = size1;
        args[i].arr = arr;
        args[i].sum = 0;
        args[i].j_left = -1;
        args[i].j_right = -1;
        args[i].flag_in = true;
    }   

    for(int i = 0; i < p - m1; i++){
        args[i + m1].n = n;
        args[i + m1].p = p;
        args[i + m1].tid = m1 + i;
        args[i + m1].indx = i * size2 + m1 * size1;
        args[i + m1].size = size2;
        args[i + m1].arr = arr;
        args[i + m1].sum = 0;
        args[i + m1].j_left = -1;
        args[i + m1].j_right = -1;
        args[i + m1].flag_in = true;
    }
    
    for(int i = 0; i < p; i++){
        pthread_create(th + i, NULL, func, (void*)(args + i));
    }

    for(int i = 0; i < p; i++){
        pthread_join(th[i], NULL);
    }

    for(int i = 0; i < n; i++){
        printf("%lf ", arr[i]);
    }

    free(args);
    free(th);
    fclose(fin);
    free(arr);
    return 0;
}