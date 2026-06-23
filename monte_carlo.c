#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 8
#define MTTCA 445.0
#define MTTBR 4.0

/* генерация времени до следующей поломки */
double expovariate(double rate) {
    /* случайное число от 0 до 1 (строго больше 0) */
    double u = (rand() + 1.0) / (RAND_MAX + 2.0);
    return -log(u) / rate;
}

int main() {
    srand(time(NULL));

    double alpha = 1.0 / MTTCA;
    double mu = 1.0 / MTTBR;
    double total_time = 0.0;

    for (int i = 0; i < 10000000; ++i) {
        int state = 0;      
        double time_passed = 0.0;
        
        while (state != 2) {
            if (state == 0) {
                double time_to_fail = expovariate(N * alpha);
                time_passed += time_to_fail;
                state = 1;
            } 
            else if (state == 1) {
                double time_to_repair = expovariate(mu);
                double time_to_fail_2 = expovariate((N - 1) * alpha);
                
                if (time_to_repair < time_to_fail_2) {
                    time_passed += time_to_repair;
                    state = 0;
                }
                else {
                    time_passed += time_to_fail_2;
                    state = 2;
                }
            }
        }
        total_time += time_passed;
    }
    double mttpl_simulated = total_time / 10000000;
    printf("Среднее время до потери пакета (MTTPL): %.2f\n", mttpl_simulated);
    return 0;
}