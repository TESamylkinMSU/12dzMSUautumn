#include <stdio.h>
#include <stdlib.h>
//допустим мы прогнали все и нужен ласт цикл
double * work_with_arr()
{   
    int no_ma=0,find_ma;
    for(int i =0; i < len;i++)
    {
        for (int j = i+1;j<len;j++)
        {
            int helper=1;
            if (fabs(arr[i]-arr[j])<eps)
            {
                helper++;
            }
            if (helper>no_ma)
            {
                no_ma=helper;
                find_ma=arr[i];
            }
        }
    }
    return find_ma;
}
