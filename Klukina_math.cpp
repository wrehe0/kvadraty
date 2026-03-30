#include "Klukina_math.h"
#include <iostream> 
#include <string>
#include <cstdlib>
#include <cmath>

int needmath (int a, int b){
    int q = 0;
    while (a > 0 && b > 0) {
        if (a >= b) {
            q += a / b; // добавляем количество квадратов
            a %= b;         // оставляем остаток
        } else {
            q += b / a;
            b %= a;
        }
    }
    int result = q;
    return result;
}