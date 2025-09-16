#include <iostream>
#include <cstdio>
using namespace std;

template <typename T>
class MaxHeap // 大根堆
{
private:
    T *arr;
    int capacity;
    int size;

    void ensureCapacity()
    {
        if (size == capacity)
        {
            capacity *= 2;
            T *temp = new T[capacity];
            for (int i = 0; i < size; i++)
            {
                temp[i] = arr[i];
            }
            delete[] arr;
            arr = temp;
        }
    }

    void heapUp(int index)
    {
        int parent = (index - 1) >> 1;
        while (index > 0 && arr[index] > arr[parent])
        {
            swap(arr[index], arr[parent]);
            index = parent;
            parent = (index - 1) >> 1;
        }
    }
    void heapDown(int index)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;
        if (left < size && arr[left] > arr[largest])
        {
            largest = left;
        }
        if (right < size && arr[right] > arr[largest])
        {
            largest = right;
        }
        if (largest != index)
        {
            swap(arr[index], arr[largest]);
            heapDown(largest);
        }
    }

public:
    MaxHeap(int capacity = 500)
    {
        this->capacity = capacity;
        this->size = 0;
        this->arr = new T[capacity];
    }
    ~MaxHeap()
    {
        delete[] arr;
    }
    void insert(T value)
    {
        ensureCapacity();
        arr[size] = value;
        heapUp(size);
        size++;
    }
    void removeMax()
    {
        if (size == 0)
        {
            return;
        }
        arr[0] = arr[size - 1];
        size--;
        heapDown(0);
    }
    T getMax()
    {
        if (size == 0)
        {
            return T();
        }
        return arr[0];
    }
};

struct node
{
    int index;
    int value;
    node(int index, int value)
    {
        this->index = index;
        this->value = value;
    }
    node()
    {
        this->index = -1;
        this->value = 0;
    }
    bool operator<(const node &other) const // 运算符重载支持堆操作
    {
        return this->value < other.value;
    }
    bool operator>(const node &other) const
    {
        return this->value > other.value;
    }
    bool operator<=(const node &other) const
    {
        return this->value <= other.value;
    }
    bool operator>=(const node &other) const
    {
        return this->value >= other.value;
    }
    bool operator==(const node &other) const
    {
        return this->value == other.value;
    }
    node operator=(const node &other)
    {
        this->index = other.index;
        this->value = other.value;
        return *this;
    }
};

void mergeSort(int *arr, int l, int n);
void merge(int *arr, int l, int mid, int r);
void query(long long p, long long q);
int n;
const int X_MAX = 2e6;
int *x,
    *cnt;
int main()
{
    scanf("%d", &n);
    x = new int[n];
    cnt = new int[n];
    MaxHeap<struct node> heap(n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &x[i]);
    }
    long long m, front = 0;
    for (int i = 0; i < n; i++)
    {
        scanf("%lld", &m);
        if (m > i)
            m = i;
        front = max(front, i - m);
        while (heap.getMax().index != -1 && heap.getMax().index < front)
        {
            heap.removeMax();
        }
        cnt[i] = heap.getMax().value;
        heap.insert(node(i, x[i]));
    }
    mergeSort(cnt, 0, n - 1);
    int t;
    scanf("%d", &t);
    for (int i = 0; i < t; i++)
    {
        long long p, q;
        scanf("%lld %lld", &p, &q);
        if (p > X_MAX)
            p = X_MAX + 1;
        if (q > X_MAX)
            q = X_MAX + 1;
        query(p, q);
    }
    return 0;
}

void mergeSort(int *arr, int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) >> 1;
    mergeSort(arr, l, mid);
    mergeSort(arr, mid + 1, r);
    merge(arr, l, mid, r);
}

void merge(int *arr, int l, int mid, int r)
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

void query(long long p, long long q)
{
    int cnt_p = 0,
        cnt_q = 0;
    int l = 0, r = n;
    while (l < r)
    {
        int mid = (l + r) >> 1;
        p <= cnt[mid] ? r = mid : l = mid + 1;
    }
    cnt_p = l;
    l = 0, r = n;
    while (l < r)
    {
        int mid = (l + r) >> 1;
        q <= cnt[mid] ? r = mid : l = mid + 1;
    }
    cnt_q = l - cnt_p;
    printf("%d %d\n", cnt_p, cnt_q);
    return;
}
// 4294967295
// 2147483648

/*
7
1 2 3 4 1000 100 20
1 2 3 3 3 4 3
2
3 5
2147483648 2147483649
*/