#include <iostream>
#include <time.h>
#include <omp.h>

//f(x)=x²
double f(double x){
    return x*x;
}

//sequencial
double trapezio_seq(double (*func)(double), double a, double b, int n){
    double h = (b - a) / n;
    double soma = func(a) + func(b);

    for (int i = 1; i < n; i++){
        double xi = a + i * h;
        soma += 2 * func(xi);
    }

    return (h / 2.0) * soma;
}

//paralelo
double trapezio_par(double (*func)(double), double a, double b, int n){
    double h = (b - a) / n;
    double soma = func(a) + func(b);

    #pragma omp parallel for reduction(+:soma)
    for (int i = 1; i < n; i++){
        double xi = a + i * h;
        soma += 2 * func(xi);
    }

    return (h / 2.0) * soma;
}

int main() {
    //variaveis
    double a = 0.0, b = 1.0;
    int n = 1000000000;

    //sequencial
    double start_seq = omp_get_wtime();
    double res_seq = trapezio_seq(f, a, b, n);
    double end_seq = omp_get_wtime();

    //paralelo
    double start_par = omp_get_wtime();
    double res_par = trapezio_par(f, a, b, n);
    double end_par = omp_get_wtime();

    std::cout << "Resultado sequencial: " << res_seq 
              << " Tempo: " << (end_seq - start_seq) << " s\n";

    std::cout << "Resultado paralelo: " << res_par 
              << " Tempo: " << (end_par - start_par) << " s\n";

    return 0;
}