int find_min=0;now_len;last_min=0;dist=0;
for(int i=1,i<len-1,i++)
{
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
int start=i;end=i;
while (end+1<len && fabs(arr[end]-arr[end+1])<eps)
{
end++;
}
if (arr[end]<arr[end+1] && end+1<len)
{
find_min++;
if (find_min>=2)
{
now_len=now_len=start-last_min-1;
if (now_len>dist) dist=now_len;
}
last_min=end;
i=end;
}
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
