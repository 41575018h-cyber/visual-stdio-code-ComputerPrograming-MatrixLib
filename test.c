#include "matrix.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int test_matrixAdd(void);
int test_elementWiseMultiply(void);

static void check(float *out, float expected[9])
{
    assert(out);
    for(int i=0;i<9;i++) assert(fabsf(out[i]-expected[i])<1e-4f);
}

int main(void)
{
    float a[]={1,2,3,0,1,4,5,6,0};
    float id[]={1,0,0,0,1,0,0,0,1};
    float inverse[]={-24,18,5,20,-15,-4,-5,4,1};
    float singular[]={1,2,3,2,4,6,0,0,0};
    float zero[9]={0};
    test_matrixAdd();
    test_elementWiseMultiply();
    check(matrixAdd(a,id,3,3),(float[]){2,2,3,0,2,4,5,6,1});
    check(elementWiseMultiply(a,id,3,3),(float[]){1,0,0,0,1,0,0,0,0});
    check(matrixMultiply3x3(a,inverse,3,3,3),id);
    check(transpose(a,3,3),(float[]){1,0,5,2,1,6,3,4,0});
    assert(*determinant2x2((float[]){1,2,3,4})==-2);
    assert(*determinant3x3(a)==1);
    check(adjoint(a,3,3),inverse);
    check(invMatrix3x3(a,3,3),inverse);
    assert(!invMatrix3x3(singular,3,3));
    check(pseudoInverse(a,3,3),inverse);
    check(pseudoInverse(singular,3,3),(float[]){1.f/70,2.f/70,0,2.f/70,4.f/70,0,3.f/70,6.f/70,0});
    check(pseudoInverse(zero,3,3),zero);
    puts("PASS: all 9 matrix operations");
    return 0;
}
