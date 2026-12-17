#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
using Clock=chrono::steady_clock;
void selection(vector<int>&a){for(size_t i=0;i+1<a.size();++i){size_t m=i;for(size_t j=i+1;j<a.size();++j)if(a[j]<a[m])m=j;if(m!=i)swap(a[i],a[m]);}}
int cmp(const void*x,const void*y){int a=*static_cast<const int*>(x),b=*static_cast<const int*>(y);return (a>b)-(a<b);}
int median3(int a,int b,int c){if(a<b)return b<c?b:max(a,c);return a<c?a:max(b,c);}
void quick(vector<int>&a,int lo,int hi){while(lo<hi){int p=median3(a[lo],a[lo+(hi-lo)/2],a[hi]);int lt=lo,i=lo,gt=hi;while(i<=gt){if(a[i]<p)swap(a[lt++],a[i++]);else if(a[i]>p)swap(a[i],a[gt--]);else ++i;}if(lt-lo<hi-gt){quick(a,lo,lt-1);lo=gt+1;}else{quick(a,gt+1,hi);hi=lt-1;}}}
template<class F> double timed(vector<int> a,F f){auto s=Clock::now();f(a);auto e=Clock::now();return chrono::duration<double,micro>(e-s).count();}
int main(){mt19937 rng(20261217);int ns[]={10,20,50,100,200,500,1000,2000,5000,10000};puts("size;selection_us;quicksort_us;qsort_us;samples");for(int n:ns){int reps=100;vector<double>s,q,c;for(int r=0;r<reps;r++){vector<int>x(n);for(int&v:x)v=(int)(rng()%2000001)-1000000;s.push_back(timed(x,[](auto&a){selection(a);}));q.push_back(timed(x,[](auto&a){quick(a,0,(int)a.size()-1);}));c.push_back(timed(x,[](auto&a){qsort(a.data(),a.size(),sizeof(int),cmp);}));}auto avg=[](auto&v){return accumulate(v.begin(),v.end(),0.0)/v.size();};printf("%d;%.3f;%.3f;%.3f;%d\n",n,avg(s),avg(q),avg(c),reps);}}
