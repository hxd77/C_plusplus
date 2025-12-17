#include<complex>
#include<iostream>
#include<vector>
using namespace std;

using cd=complex<double>;
const double PI=acos(-1);

int reverse(int num,int lg_n) //位反转 把整数num的二进制表示(只看lg_n位)
{
    int res=0; //用来存反转后的结果
    for(int i=0;i<lg_n;i++) //遍历每一位
    {
        if(num&(1<<i)) //判断num的第i位是否是1
        {
            res|=1<<(lg_n-1-i); //lg_n-1-i表示翻转后的位置
        }
    }
    return res;
    /*
    | i（原下标） | 二进制 | 反转后二进制 | reverse(i,3) |
    | ------ | --- | ------ | ------------ |
    | 0      | 000 | 000    | 0            |
    | 1      | 001 | 100    | 4            |
    | 2      | 010 | 010    | 2            |
    | 3      | 011 | 110    | 6            |
    | 4      | 100 | 001    | 1            |
    | 5      | 101 | 101    | 5            |
    | 6      | 110 | 011    | 3            |
    | 7      | 111 | 111    | 7            |
    n=8
    层 0： [0 1 2 3 4 5 6 7]
    层 1： [0 2 4 6] [1 3 5 7]
    层 2： [0 4] [2 6] [1 5] [3 7]
    层 3： [0] [4] [2] [6] [1] [5] [3] [7]
    最终顺序正好是 : 0 4 2 6 1 5 3 7
    */
}

void fft(vector<cd>&a,bool invert)
{
    int n=a.size(); //n是2的幂次
    int lg_n=0;
    while((1<<lg_n)<n) //找最小的lg_n,找到最小的lg_n=log_2(n)
    {
        lg_n++;
    }

    for(int i=0;i<n;i++)
    {
        if(i<reverse(i,lg_n)) //如果i小于位翻转的结果
        {
            swap(a[i],a[reverse(i,lg_n)]);//则交换位置
        }
    }
    /*
    a = [a0, a1, a2, a3, a4, a5, a6, a7]
    n = 8
    lg_n = 3

    位反转映射表
    i	二进制	reverse(i,3)
    0	000	    0
    1	001	    4
    2	010	    2
    3	011	    6
    4	100	    1
    5	101	    5
    6	110	    3
    7	111	    7
    最终结果:
    [a0, a4, a2, a6, a1, a5, a3, a7]
    */

    for(int len=2;len<=n;len<<=1){ //当前层的子问题长度
        double ang=2*PI/len*(invert?-1:1); //单位根2*PI/len
        cd wlen(cos(ang),sin(ang)); //e^{2PI*i/n}
        for(int i=0;i<n;i+=len) //内层循环，每个子问题,每个长度位len的子数组，做一轮蝶形运算
        {
            cd w(1); //初始化旋转因子1
            for(int j=0;j<len/2;j++) //
            {
                cd u=a[i+j],v=a[i+j+len/2]*w;
                a[i+j]=u+v;
                a[i+j+len/2]=u-v;
                w*=wlen;
            }
        }
    }
    /*
    初始序列为 {a0,a1,a2,a3,a4,a5,a6,a7}
    一次二分之后 {a0,a2,a4,a6},{a1,a3,a5,a7}
    两次二分之后 {a0,a4}{a2,a6},{a1,a5},{a3,a7}
    三次二分之后 {a0}{a4}{a2}{a6}{a1}{a5}{a3}{a7}
    迭代FFT是自底向上,每层处理长度为len=2,4,8的子数组
    第一层:len=2 
    
    子数组 [a0,a4]
    u = a0, v = a4 * 1 w_n^0=1
    a0 = u + v
    a4 = u - v
    
    w^1
    子数组 [a2, a6]
    a2 = a2 + a6
    a6 = a2 - a6  (记得用临时变量)

    w^2
    子数组 [a1, a5]
    a1 = a1 + a5
    a5 = a1 - a5

    w^3
    子数组 [a3, a7]
    a3 = a3 + a7
    a7 = a3 - a7
    */

    /*
    第二层：len = 4

    每个长度为 4 的子数组做 4 点 FFT：
    子数组 [a0, a4, a2, a6]
    wlen = e^(2πi / 4) = i
    对每对 (0,2) 和 (1,3) 做蝶形：
    i=0
    j=0: u = a0, v = a2 * w^0 = a2
          a0 = u + v
          a2 = u - v
    
    i=4
    j=1: u = a4, v = a6 * w^1 = a6 * i
          a4 = u + v
          a6 = u - v

    子数组 [a1, a5, a3, a7] 同理。

    第三层：len = 8
    整个数组 [a0, a4, a2, a6, a1, a5, a3, a7] 做 8 点 FFT：
    wlen = e^(2πi / 8)
    i=0
    j = 0..3，每次蝶形：
    j=0: u = a0, v = a1 * w^0 = a1
          a0 = u + v
          a1 = u - v
    j=1: u = a4, v = a5 * w^1
          a4 = u + v
          a5 = u - v
    j=2: u = a2, v = a3 * w^2
          a2 = u + v
          a3 = u - v
    j=3: u = a6, v = a7 * w^3
          a6 = u + v
          a7 = u - v
    w 每次 *= wlen（旋转因子）
    */
    if(invert){ //如果是IFFT
        for(cd&x:a)//引用a就地修改
        {
            x/=n;//每个x除以n归一化
        }
    }
}
