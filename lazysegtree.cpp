#include <bits/stdc++.h>
using namespace std;
class sgt
{
public:
    vector<int> seg;
    vector<int> lazy;
    sgt(int n)
    {
        seg.resize(4 * n + 1);
        lazy.resize(4 * n + 1);
    }
 
    int build(int idx, int low, int high, vector<int> &v)
    {
        if (low == high)
        {
            return seg[idx] = v[low];
        }
        int mid = (low + high) >> 1;
 
        int left = build(idx * 2 + 1, low, mid, v);
        int right = build(idx * 2 + 2, mid + 1, high, v);
 
        return seg[idx] = (left + right);
    }
 
    int query(int idx, int low, int high, int l, int r)
    {
        if (lazy[idx])
        {
            seg[idx] += lazy[idx] * (high - low + 1);
            if (low != high)
            {
                lazy[2 * idx + 1] += lazy[idx];
                lazy[2 * idx + 2] += lazy[idx];
            }
            lazy[idx] = 0;
        }
 
        if (low > r or high < l)
        {
            return 0;
        }
        else if (l <= low and high <= r)
        {
            return seg[idx];
        }
        else
        {
            int mid = (low + high) >> 1;
            int left = query(2 * idx + 1, low, mid, l, r);
            int right = query(2 * idx + 2, mid + 1, high, l, r);
 
            return (left + right);
        }
    }
    void update(int idx, int low, int high, int l, int r, int val)
    {
        if (lazy[idx])
        {
            seg[idx] += lazy[idx] * (high - low + 1);
 
            if (low != high)
            {
                lazy[2 * idx + 1] += lazy[idx];
                lazy[2 * idx + 2] += lazy[idx];
            }
 
            lazy[idx] = 0;
        }
        if (r < low or high < l)
        {
            // no overlap
        }
        else if (l <= low and high <= r)
        {
 
            seg[idx] += val * (high - low + 1);
 
            if (low != high)
            {
                lazy[2 * idx + 1] += val;
                lazy[2 * idx + 2] += val;
            }
 
            return;
        }
        else
        {
            int mid = (low + high) >> 1;
 
            update(2 * idx + 1, low, mid, l, r, val);
            update(2 * idx + 2, mid + 1, high, l, r, val);
            seg[idx]=seg[2*idx+1]+seg[2*idx+2];
        }
    }
};