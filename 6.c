#include <stdio.h>
#include <stdlib.h>
#define eps 1.e-10
#include <math.h>
void print_arr(double * arr,int len,double most);
void print_arr(double * arr,int len, double most)
{
    int p = 0;
    printf("array:\n");
    for (int i=0;i<len;i++)
    {   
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
    int g = 0,ma=0,maximus=0;
    double find_ma=arr[0],find_min=arr[0], most;
    for (int i =1;i<len;i++)
    {
        if (arr[i]>find_ma) find_ma=arr[i];
        if (arr[i]<find_min) find_min=arr[i];
    }
    if (fabs(find_ma-find_min)<eps)
    {
        printf("all elements are the same");
        if (fabs(arr[0])<eps)
        {
            most = 1.;
        }
        else
        {
            most = 0.;
        }
        *out_most=most;
        return -1;
    }
    while (find_ma-g>=find_min)
    {   
        ma=0;
        for (int i = 0;i <len;i++)
        {   
            if (fabs(arr[i]-find_ma+g)<eps)
            {
                ma++;
            }
            if (ma>maximus) maximus=ma;
        }
        g++;
    }
    g=0;
    while (find_ma-g>=find_min)
    {   
        ma=0;
        for (int i = 0;i <len;i++)
        {   
            if (fabs(arr[i]-find_ma+g)<eps)
            {
                ma++;
            }
            if (ma==maximus) most=find_ma-g;
        }
        g++;
    }
    *out_most=most;
    return 0;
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
        *len=1;
        return arr;
    }
    arr[0]=a;
    while (fscanf(f,"%lf",&current )== 1)
    {   
        if (i>=*capacity)
        {
            *capacity*=2;
            arr=(double*)realloc(arr,*capacity*sizeof(double));
        }
        arr[i] = current;
        ++i;
    }
    *len = i;
    return arr;
}
int main(void)
{   
    FILE * f = fopen("numbers.txt","r");
    int len =0,capacity=0;
    double most;
    double * arr = make_arr(f,&len,&capacity);
    if (f == NULL)
    {
        printf("File Error");
        return -1;
    }
    work_with_arr(arr,len, &most);
    print_arr(arr,len,most);
    free(arr);
    return 0;
} 
