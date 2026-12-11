#include <stdio.h>
#include <stdlib.h>
void print_arr(double * arr,int len);
void print_arr(double * arr,int len)
{
    printf("array:\n");
    for (int i=0;i<len;i++) printf("arr[%d] = %.1lf\n",i,arr[i]);
}
double * work_with_arr(double *arr,int *out_len);
double * work_with_arr(double *arr,int *out_len)
{
    double p;
    for (int i =1;i <*out_len; i++)
    {
        int k = i;
        while (k>0 && arr[k-1]<0 && arr[k]>0)
        {
            p = arr[k-1];
            arr[k-1] = arr[k];
            arr[k] = p;
            k+=(-1);
        }
    }
    *out_len=*out_len;
    return arr;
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
