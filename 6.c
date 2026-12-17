#include <stdio.h>
#include <stdlib.h>
#define eps 1.e-10
#include <math.h>
//допустим мы прогнали все и нужен ласт цикл
void print_arr(double * arr,int len,double most);
void print_arr(double * arr,int len, double most)
{
    printf("array:\n");
    for (int i=0;i<len;i++)
    {   
        int p = 0
        if (fabs(arr[i]-most)>eps)  
        {
            printf("arr[%d] = %.1lf\n",p,arr[i]);
            p++;
        }
    }   
}
int work_with_arr(double *arr, int len, double *out_most);
int work_with_arr(double *arr, int len, double *out_most)
{
    // 1) максимум
    int max_v = (int)arr[0];
    for (int i = 1; i < len; i++)
        if ((int)arr[i] > max_v) max_v = (int)arr[i];

    // 2) массив частот через malloc + зануление вручную
    int *cnt = (int *)malloc((max_v + 1) * sizeof(int));
    for (int i = 0; i <= max_v; i++)
        cnt[i] = 0;

    for (int i = 0; i < len; i++)
        cnt[(int)arr[i]]++;

    // 3) ищем самое частое
    int no_ma = 0, find_ma = 0;
    for (int i = 0; i <= max_v; i++)
        if (cnt[i] > no_ma) { no_ma = cnt[i]; find_ma = i; }

    free(cnt);

    *out_most = find_ma;
    return len;
}
double * make_arr(FILE*f,int *len,int*capacity);
double * make_arr(FILE*f,int *len,int*capacity)
{
    int i=1;
    double current,a;
    double *arr = NULL;
    *capacity=2;
    arr = (double*)malloc((*capacity)*sizeof(double));
    if (fscanf(f,"%lf",&a)!=1)
    {
        printf("type errror");
        arr[0]=-1;
        return arr;
    }
    arr[0]=a;
    while (fscanf(f,"%lf",&current )== 1)
    {   
        if (i>*capacity)
        {
            *capacity*=2;
            arr=(double*)realloc(arr,*capacity*sizeof(double));
        }
        arr[i-1] = current;
        ++i;
    }
    *len = i;
    return arr;
}
int main(void)
{   
    FILE * f = fopen("numbers.txt","r");
    int len =0,capacity=0;
    if (f == NULL)
    {
        printf("File Error");
        return -1;
    }
    double * arr = make_arr(f,&len,&capacity);
    work_with_arr(arr,&len);
    print_arr(arr,len);
    free(arr);
    return 0;
} 
