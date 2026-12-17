#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <vector>
using namespace std; using Clock=chrono::steady_clock;
void selection(vector<int>&a){for(size_t i=0;i+1<a.size();++i){size_t m=i;for(size_t j=i+1;j<a.size();++j)if(a[j]<a[m])m=j;if(m!=i)swap(a[i],a[m]);}}
int cmp(const void*x,const void*y){int a=*static_cast<const int*>(x),b=*static_cast<const int*>(y);return (a>b)-(a<b);}
int median3(int a,int b,int c){if(a<b)return b<c?b:max(a,c);return a<c?a:max(b,c);}
void quick(vector<int>&a,int lo,int hi){while(lo<hi){int p=median3(a[lo],a[lo+(hi-lo)/2],a[hi]);int lt=lo,i=lo,gt=hi;while(i<=gt){if(a[i]<p)swap(a[lt++],a[i++]);else if(a[i]>p)swap(a[i],a[gt--]);else ++i;}if(lt-lo<hi-gt){quick(a,lo,lt-1);lo=gt+1;}else{quick(a,gt+1,hi);hi=lt-1;}}}
template<class F> double timed(vector<int>a,F f){auto s=Clock::now();f(a);auto e=Clock::now();return chrono::duration<double,micro>(e-s).count();}
vector<int> make(int n,int type,mt19937&r){vector<int>a(n);if(type==0)for(int&x:a)x=(int)(r()%2000001)-1000000;else if(type==1)iota(a.begin(),a.end(),0);else if(type==2){iota(a.begin(),a.end(),0);reverse(a.begin(),a.end());}else if(type==3){iota(a.begin(),a.end(),0);for(int k=0;k<max(1,n/100);k++){int x=r()%n,y=r()%n;swap(a[x],a[y]);}}else fill(a.begin(),a.end(),42);return a;}
int main(){mt19937 r(20261217);const char*names[]={"random","ascending","descending","nearly_sorted","equal"};puts("type;size;selection_us;quicksort_us;qsort_us;samples");for(int t=0;t<5;t++){vector<double>s,q,c;for(int z=0;z<100;z++){auto x=make(10000,t,r);s.push_back(timed(x,[](auto&a){selection(a);}));q.push_back(timed(x,[](auto&a){quick(a,0,(int)a.size()-1);}));c.push_back(timed(x,[](auto&a){qsort(a.data(),a.size(),sizeof(int),cmp);}));}auto avg=[](auto&v){return accumulate(v.begin(),v.end(),0.0)/v.size();};printf("%s;10000;%.3f;%.3f;%.3f;100\n",names[t],avg(s),avg(q),avg(c));}}
