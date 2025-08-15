#include <modernc/utils.h>

DEFINE_POW(int)

int main(){
    printf(FORMAT("2pow3: %d, 2pow10: %d", pow_int(2, 3), pow_int(2, 10)));
}