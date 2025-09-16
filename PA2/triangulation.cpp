#include <iostream>
#include <algorithm>
#include <cstdio>
#include <vector>
#include <stack>
#include <climits>

using namespace std;

struct Point
{
    int x;
    int y;
    bool section; // 0 for down chain, 1 for up chain
    Point(int x = 0, int y = 0, bool section = 0) : x(x), y(y), section(section) {}
};
int n;
int xleft = INT_MAX, xright = INT_MIN;
int xleftindex, xrightindex;
vector<Point> points;

bool is_reflex_vertex(const Point &a, const Point &b, const Point &c)
{ // a-b-c
    // check if point b is a reflex vertex
    double kbc = (double)(c.y - b.y) / (double)(c.x - b.x);
    double kab = (double)(a.y - b.y) / (double)(a.x - b.x);
    if (b.section == 0)
    { // down chain
        return kbc < kab;
    }
    else
    { // up chain
        return kbc > kab;
    }
}

int main()
{
    // freopen("tri_input.txt", "r", stdin);
    // freopen("tri_output.txt", "w", stdout);
    scanf("%d", &n);
    points.resize(n);
    for (int i = 0; i < n; i++)
    {
        int x, y;
        scanf("%d %d", &x, &y);
        points[i] = Point(x, y);
        if (x < xleft)
        {
            xleft = x;
            xleftindex = i;
        }
        if (x > xright)
        {
            xright = x;
            xrightindex = i;
        } // 获得最左边以及最右边的点，用于上下两条链的拆分。
    }
    for (int i = xleftindex; i != xrightindex; i = (i + 1) % n)
    {
        points[i].section = 0;
    }
    for (int i = xrightindex; i != xleftindex; i = (i + 1) % n)
    {
        points[i].section = 1;
    }
    sort(points.begin(), points.end(), [](const Point &a, const Point &b)
         { return a.x < b.x; });
    // 确定拆分点的上下链归属
    points[0].section = points[1].section;
    points[n - 1].section = points[n - 2].section;

    // 扫描线算法
    stack<Point> st;
    st.push(points[0]);
    st.push(points[1]);
    for (int i = 2; i < n; i++)
    {
        Point top = st.top();
        st.pop();
        if (points[i].section != top.section)
        {
            Point tmp1 = top;
            while (st.size() > 0)
            {
                Point tmp2 = st.top();
                printf("%d %d %d %d %d %d\n", points[i].x, points[i].y, tmp1.x, tmp1.y, tmp2.x, tmp2.y);
                tmp1 = tmp2;
                st.pop();
            }
            st.push(top);
            st.push(points[i]);
        }
        else
        {
            Point adjoint = st.top();
            if (is_reflex_vertex(adjoint, top, points[i]))
            {
                st.push(top);
                st.push(points[i]);
            }
            else
            {
                while (!is_reflex_vertex(adjoint, top, points[i]) && st.size() > 0)
                {
                    printf("%d %d %d %d %d %d\n", points[i].x, points[i].y, adjoint.x, adjoint.y, top.x, top.y);
                    top = adjoint;
                    st.pop();
                    if (st.size() > 0)
                        adjoint = st.top();
                }
                st.push(top);
                st.push(points[i]);
            }
        }
    }
    return 0;
}