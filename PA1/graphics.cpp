#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;
int n, m;
int *x, *y;
bool isAtRight(int rank, int qx, int qy)
{
    return ((long long)x[rank]) * qy + ((long long)y[rank]) * qx > (long long)x[rank] * (long long)y[rank];
} //(qx,qy)这个点在x[rank],y[rank]确定的直线右边
bool isAtLeft(int rank, int qx, int qy)
{
    return ((long long)x[rank]) * qy + ((long long)y[rank]) * qx < (long long)x[rank] * (long long)y[rank];
} //(qx,qy)这个点在x[rank],y[rank]确定的直线左边
bool isOnLine(int rank, int qx, int qy)
{
    return ((long long)x[rank]) * qy + ((long long)y[rank]) * qx == (long long)x[rank] * (long long)y[rank];
} //(qx,qy)这个点在x[rank],y[rank]确定的直线上
void mergeSort(int arr[], int l, int r);
void merge(int arr[], int l, int mid, int r);
int search(int qx, int qy)
{
    if (isAtLeft(0, qx, qy))
        return 0;
    int l = 0, r = n;
    //[l,r)
    while (r - l > 1)
    {
        int mid = (l + r) >> 1;
        if (isAtRight(mid, qx, qy))
            l = mid;
        else
            r = mid;
    }
    while (r < n && isOnLine(r, qx, qy))
        r++;
    return r;
}
int main()
{
    scanf("%d", &n);
    x = new int[n];
    y = new int[n];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", x + i);
    }
    for (int i = 0; i < n; i++)
    {
        scanf("%d", y + i);
    }
    // qsort(x, n, sizeof(int), [](const void *a, const void *b) -> int
    //       { return *(int *)a - *(int *)b; });
    // qsort(y, n, sizeof(int), [](const void *a, const void *b) -> int
    //       { return *(int *)a - *(int *)b; });
    mergeSort(x, 0, n - 1);
    mergeSort(y, 0, n - 1);
    scanf("%d", &m);
    for (int i = 0; i < m; i++)
    {
        int qx, qy;
        scanf("%d %d", &qx, &qy);
        printf("%d\n", search(qx, qy));
    }
    delete[] x;
    delete[] y;
    return 0;
}

void mergeSort(int arr[], int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) >> 1;
    mergeSort(arr, l, mid);
    mergeSort(arr, mid + 1, r);
    merge(arr, l, mid, r);
}

void merge(int arr[], int l, int mid, int r)
{
    int *temp = new int[r - l + 1];
    int i = l, j = mid + 1, k = 0;
    while (i <= mid && j <= r)
    {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    while (i <= mid)
        temp[k++] = arr[i++];
    while (j <= r)
        temp[k++] = arr[j++];
    for (int i = 0; i < k; i++)
        arr[l + i] = temp[i];
    delete[] temp;
}