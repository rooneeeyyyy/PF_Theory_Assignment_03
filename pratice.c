#include <stdio.h>
void preinpost(int n){
    if (n==0) return;
    printf("%d", n);
    preinpost(n-1);
    printf("%d", n);
    preinpost(n-1);
    printf("%d", n);
    return;
}

int main() {
    preinpost(2);
    
    return 0;
}