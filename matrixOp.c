#include "matrix.h"
#include <math.h>
#include <stddef.h>

float *transpose(float *A, int rows, int cols)
{
    static float result[9];
    if (!A || rows!=3 || cols!=3) return NULL;
    for (int i=0;i<rows;i++)
        for (int j=0;j<cols;j++)
            result[j*rows+i]=A[i*cols+j];
    return result;
}

float *determinant2x2(float *a)
{
    static float d;
    if (!a) return NULL;
    d=a[0]*a[3]-a[1]*a[2];
    return &d;
}

/* Cyclic row and column order incorporates the cofactor sign. */
static double cofactor(float *a,int i,int j)
{
    int r=3*((i+1)%3), s=3*((i+2)%3), c=(j+1)%3, d=(j+2)%3;
    return (double)a[r+c]*a[s+d]-(double)a[r+d]*a[s+c];
}

static double det(float *a)
{
    return a[0]*cofactor(a,0,0)+a[1]*cofactor(a,0,1)+a[2]*cofactor(a,0,2);
}

float *determinant3x3(float *a)
{
    static float d;
    if (!a) return NULL;
    d=(float)det(a);
    return &d;
}

float *adjoint(float *a,int rows,int cols)
{
    static float adj[9];
    if (!a || rows!=3 || cols!=3) return NULL;
    for (int i=0;i<3;i++)
        for (int j=0;j<3;j++)
            adj[3*i+j]=(float)cofactor(a,j,i);
    return adj;
}

float *invMatrix3x3(float *a,int rows,int cols)
{
    static float inv[9];
    if (!a || rows!=3 || cols!=3) return NULL;
    double d=det(a);
    if (d==0) return NULL;
    for (int i=0;i<3;i++)
        for (int j=0;j<3;j++)
            inv[3*i+j]=(float)(cofactor(a,j,i)/d);
    return inv;
}

/* One-sided Jacobi SVD: orthogonalize columns of B=A*V.
   A+ = sum of v_k * b_k^T / ||b_k||^2 over nonzero columns. */
float *pseudoInverse(float *a,int rows,int cols)
{
    static float result[9];
    if (!a || rows!=3 || cols!=3) return NULL;
    double b[3][3], v[3][3]={{1,0,0},{0,1,0},{0,0,1}};
    for (int i=0;i<9;i++) b[i/3][i%3]=a[i];
    for (int sweep=0;sweep<30;sweep++) {
        int changed=0;
        for (int p=0;p<2;p++) for (int q=p+1;q<3;q++) {
            double x=0,y=0,z=0;
            for (int i=0;i<3;i++) {
                x+=b[i][p]*b[i][p];
                y+=b[i][q]*b[i][q];
                z+=b[i][p]*b[i][q];
            }
            if (fabs(z)<=1e-14*sqrt(x*y)) continue;
            changed=1;
            double tau=(y-x)/(2*z);
            double t=copysign(1.0,tau)/(fabs(tau)+hypot(1,tau));
            double c=1/sqrt(1+t*t),s=t*c;
            for (int i=0;i<3;i++) {
                double u=b[i][p],w=v[i][p];
                b[i][p]=c*u-s*b[i][q];
                b[i][q]=s*u+c*b[i][q];
                v[i][p]=c*w-s*v[i][q];
                v[i][q]=s*w+c*v[i][q];
            }
        }
        if (!changed) break;
    }
    double norm[3]={0},largest=0;
    for (int k=0;k<3;k++) {
        for (int i=0;i<3;i++) norm[k]+=b[i][k]*b[i][k];
        largest=fmax(largest,norm[k]);
    }
    for (int i=0;i<3;i++) for (int j=0;j<3;j++) {
        double sum=0;
        for (int k=0;k<3;k++)
            if (norm[k]>largest*1e-12) sum+=v[i][k]*b[j][k]/norm[k];
        result[3*i+j]=(float)sum;
    }
    return result;
}
