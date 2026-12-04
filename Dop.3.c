int find_min=0,now_len,last_min=-1,dist=0;
for(int i=1;i<len-1;i++)
{
    if (i==1)
    {
        int per=i;
        while (per<len && fabs(arr[0]-arr[per])<eps)
        {
            per++;
        }
        if (per<len && arr[0]<arr[per])
        {
            find_min++;
            last_min=per-1;
            i=per-1;
        }
    }
    if (arr[i-1]>arr[i] && arr[i]<arr[i+1])
    {
        find_min++;
        if (find_min>=2)
        {
            now_len=i-last_min-1;
            if (now_len>dist) dist=now_len;
        } 
        last_min=i;  
    }
    if (arr[i-1]>arr[i] && fabs(arr[i]-arr[i+1])<eps)
    {      
        int start=i,end=i;
        while (end+1<len && fabs(arr[end]-arr[end+1])<eps)
        {
            end++;
        }
        if (end+1<len && arr[end]<arr[end+1] )
        {
            find_min++;
            if (find_min>=2)
            {
                now_len=start-last_min-1;
                if (now_len>dist) dist=now_len;
            }
            last_min=end;
            i=end;
        }
        if (end ==len-1)
        {
            find_min++;
            if (find_min>=2)
            {
                now_len=start-last_min-1;
                if (now_len>dist) dist=now_len;
            }
            i=end;
            last_min=end;
        }
    }
}
if (len>=2 && arr[len-2]>arr[len-1])
    {
        find_min++;
        if (find_min>=2)
        {
            now_len=len-1-last_min-1;
            if (now_len>dist) dist=now_len;
            last_min=len-1;
        }
    }
if (find_min<2)
{
    printf("error");
    free(arr);
    return -1;
}
free(arr);
return dist;
