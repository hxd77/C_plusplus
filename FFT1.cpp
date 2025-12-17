#include<complex>
#include<iostream>
#include<vector>
using namespace std;

using cd = complex<double>;
const double PI = acos(-1);

void fft(vector<cd> & a, bool invert) {
    int n = a.size(); //多项式大小
    if (n == 1) //递归停止条件
        return;

    vector<cd> a0(n / 2), a1(n / 2);
    for (int i = 0; 2 * i < n; i++) {
        a0[i] = a[2*i]; //偶数列
        a1[i] = a[2*i+1]; //奇数列
    }
    fft(a0, invert); //递归FFT
    fft(a1, invert);

    /*
    一开始a0=[a0,a2,a4,a6],a1=[a1,a3,a5,a7]
    第一次递归得到: a0=[a0=[a0,a4],a1=[a2,a6]] a1=[a0=[a1,a5],a1=[a3,a7]]
    第二次递归:  a0=[a0=[a0=[a0],a1=[a4]],a1=[a0=[a2],a1=[a6]]]...
    然后长度为1，递归返回
    */
    double ang = 2 * PI / n * (invert ? -1 : 1);
    cd w(1), wn(cos(ang), sin(ang));//wn=e^{2PI*i/n}
    for (int i = 0; 2 * i < n; i++) {
        a[i] = a0[i] + w * a1[i]; //一开始w_n^0=1,假如n=8,则得到[a0,a1,a2,a3]
        a[i + n/2] = a0[i] - w * a1[i];//得到[a4,a5,a6,a7]
        if (invert) {
            a[i] /= 2;
            a[i + n/2] /= 2;
        }
        w *= wn;
    }
}

//创建一个用于两个多项式相乘得函数
vector<int>multiply(vector<int> const&a,vector<int>&b)
{
	vector<cd> fa(a.begin(),a.end()),fb(b.begin(),b.end());//创建两个新的vector<cd>: fa和fb
	int n=1;
	while (n<a.size()+b.size())
	{
		n<<=1; //n-系数的数量要求是2的幂次
	}
	fa.resize(n);//如果没有到n,则补0
	fb.resize(n);

    /*
    a = [1, 2, 3]   // size = 3
    b = [4, 5]      // size = 2
    a.size() + b.size() = 5
    n = 1 → 2 → 4 → 8
    fa.size() = fb.size() = 8
    */
	fft(fa,false); //正向FFT
	fft(fb,false);
	for(int i=0;i<n;i++)
	{
		fa[i]*=fb[i];   //FFT(a*b)=FFT(a)*FFT(b)
	}
	fft(fa,true); //逆FFT得到系数结果


	vector<int> result(n);
    for(int i=0;i<n;i++)
    {
        result[i]=round(fa[i].real());//real取复数的实部,round把最接近的整数读出来
    }

    int carry=0;
    for(int i=0;i<n;i++)
    {
        result[i]+=carry;
        carry=result[i]
    }
    return result;
}