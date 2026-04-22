# 第七章习题解答
## 7-1 比较类的三种继承方式public（公有继承）、proteced（保护继承）、private（私有继承）之间的差别。

解：不同的继承方式，导致不同访问属性的基类成员在派生类中的访问属性也有所不同：

公有继承，使得基类public（公有）和protected（保护）成员的访问属性都已在派生类中不变，而基类private（私有）成员不可访问。

私有继承，使得基类public（公有）和protected（保护）成员都以private（私有）成员身份出现在派生类中，而基类private（私有）成员不可访问。

保护继承中，基类public（公有）和protected（保护）成员都已protected（保护）成员身份出现在派生类中，而基类private（私有）成员不可访问。



## 7-2 派生类构造函数执行的次序是怎样的？

解：派生类构造函数执行的一般次序为：调用基类构造函数；调用成员对象的构造函数；调用派生类的构造函数体中的内容。



## 7-3 如果派生类B已经重载了基类A的一个成员函数fn1()，没有重载基类的成员函数fn2()，如何在派生类中调用基类的成员函数fn1()，fn2()？

解：调用方法为：

```c++
A::fn1();
fn2();
```



## 7-4 什么叫做虚基类？它有何作用？

解：当某类的部分或全部直接基类是从另一个基类派生而来，这些直接基类中，从上一个基类继承来的成员就拥有相同的名称，派生类对象的这些同名成员在内存中同时拥有多个拷贝，我们可以使用作用域分辨符来唯一标识并分别访问它们。我们也可以将直接基类的共同基类设置为虚基类，这是从不同的路径继承过来的该类成员在内存中只拥有一个拷贝，这样就解决了同名成员的唯一标识问题。

虚基类的声明实在派生类的声明过程中，其语法格式为：

`class 派生类名: virtual 继承方式 基类名`

上述语句声明基类为派生类的虚基类，在多继承情况下，虚基类关键字的作用范围和继承方式关键字相同，只对紧跟其后的基类起作用。声明了虚基类之后，虚基类的成员在进一步派生过程中，和派生类一起维护一个内存数据拷贝。



## 7-5 定义一个基类Shape，在此基础上派生出Rectangle和Circle，二者都有getArea()函数计算对象的面积。使用Rectangle类创建一个派生类Square。

解：源程序：

```cpp
#include<iostream>
using namespace std;
class Shape{
public:
	Shape(){};
	~Shape(){}
	virtual float getArea(){return -1;}	//将这个函数声明为虚函数，则可以通过基类的指针指向派生类的对象，并访问某个与基类同名的成员
};

class Circle:public Shape
{
public:
	Circle(float radius):itsRadius(radius){}
	~Circle(){}
	float getArea(){return 3.14*itsRadius*itsRadius;}
	private:
	float itsRadius;
};

class Rectanle:public Shape{
public:
	Rectanle(float len,float width):itsLength(len),itsWidth(width){}
	~Rectanle(){};
	virtual float getArea(){return itsLength*itsWidth;}
	virtual float getWidth(){return itsWidth;}
	virtual float getLength(){return itsLength;}
private:
	float itsWidth;
	float itsLength;
};

class Square:public Rectanle{
public:
	Square(float len);
	~Square(){}
};

Square::Square(float len):Rectanle(len,len)//正方形
{
	//Rectanle(len,len);
	/*在 C++ 中，子类对象的父类部分在构造函数开始前就必须初始化，不能在构造函数体里再去“调用父类构造函数*/
}

int main()
{
	Shape*sp;
	sp=new Circle(5);//类型兼容规则
	cout<<"The area of the Circle is " <<sp->getArea()<<endl;
	delete sp;
	sp=new Rectanle(4,6);
	cout<<"The area of the Rectanle is "<<sp->getArea()<<endl;
	delete sp;
	sp=new Square(5);
	cout<<"The area of the Square is "<<sp->getArea()<<endl;
	delete sp;
	
	return 0;
	
}
```





## 7-6 定义一个哺乳动物类Mammal，再有此派生出狗类Dog，定义一个Dog类的对象，观察基类与派生类的构造函数与析构函数的调用顺序

解：源程序：

```c++
#include<iostream>
using namespace std;
enum myColor{BLACK,WHITE};
class Mammal{
public:
	//constructors
	Mammal();
	~Mammal();

	//accessors
	int getAge() const{
		return itsAge;
	}
	void setAge(int age)
	{
		itsAge=age;
	}
	int getWeight() const
	{
		return itsWeight;
	}
	void setWeight(int weight)
	{
		itsWeight=weight;
	}
	//other methods
	void speak()const{
		cout<<"Mammal sound!\n";
	}
protected:
	int itsAge;
	int itsWeight;
};

class Dog:public Mammal
{
public:
	Dog();
	~Dog();

	myColor getColor() const{
		return itsColor;
	}
	void setColor(myColor color)
	{
		itsColor=color;
	}
	void wagTail()
	{
		cout<<"Tail waggling...\n";
	}
private:
	myColor itsColor;
};

Mammal::Mammal():itsAge(1),itsWeight(5){
	cout<<"Mammal constructor...\n";
}

Mammal::~Mammal(){
	cout<<"Mammal destructor...\n";
}

Dog::Dog():itsColor(WHITE){
	cout<<"Dog constructor...\n";
}

Dog::~Dog(){
	cout<<"Dog deconstructor...\n";
}

int main()
{
	Dog jack;
	jack.speak();
	jack.wagTail();
	cout<<" jack is "<<jack.getAge()<<" years old\n";
	return 0;
}
```

程序运行输出：

```
Mammal constructor...
Dog constructor...
Mammal sound!
Tail waggling...
 jack is 1 years old
Dog deconstructor...
Mammal destructor...
```



## 7-7 定义一个基类及其派生类，在构造函数中输出提示信息，构造派生类的对象，观察构造函数的执行情况。

解：

```c++
#include<iostream>
using namespace std;

class BaseClass
{
public:
    BaseClass();
};

BaseClass::BaseClass()
{
    cout<<"构造基类对象!"<<endl;
}

class DerivedClass:public BaseClass
{
public:
    DerivedClass();
};

DerivedClass::DerivedClass()
{
    cout<<"构造派生类对象!"<<endl;
}

int main()
{
    DerivedClass d;
    return 0;
}
```

程序运行输出:
```
构造基类对象!
构造派生类对象!
```



## 7-8 定义一个Document类，有数据成员name，从Document派生出Book类，增加数据成员pageCount。

解：

```c++
#include<iostream>
#include<cstring>
using namespace std;

class Document{
public:
    Document(){};
    Document(const char*nm);
    void PrintNameOf(); //Print name;
private:
    char*name;  //Document name
};

Document::Document(const char*nm)
{
    name=new char[strlen(nm)+1];
    strcpy(name,nm);
}

void Document::PrintNameOf()
{
    cout<<name<<endl;
}

class Book:public Document
{
public:
    Book(const char*nm,long pagecount);
    void PrintNameOf();
private:
    long pageCount;
};

Book::Book(const char*nm,long pagecount):
Document(nm)
{
    pageCount=pagecount;
}

void Book::PrintNameOf()
{
    cout<<"Name of book: ";
    Document::PrintNameOf();
}

int main()
{
    Document a("Document1");
    Book b("Book1",100);
    b.PrintNameOf();
    return 0;
}
```

程序运行输出:

```
Name of book: Book1
```



## 7-9 定义一个基类Base，有两个公有成员函数fn1()，fn2()，私有派生出Derived类，如何通过Derived类的对象调用基类的函数fn1()？

解:

```c++
#include<iostream>
using namespace std;

class Base
{
public:
    int fn1()const {return 1;}
    int fn2()const {return 2;}
};


class Derived:private Base
{
public:
    int fn1() {return Base::fn1();}
    int fn2() {return Base::fn2();}
};

int main()
{
    Derived a;
    a.fn1();
    return 0;
}
```



## 7-10 定义一个Object类，有数据成员weight及相应的操作函数，由此派生出Box类，增加数据成员height和width及相应的操作函数，声明一个Box对象，观察构造函数与析构函数的调用顺序。

解:

```c++
#include<iostream>
using namespace std;

class Object{
public:
    Object()
    {
        cout<<"构造Object对象"<<endl;
        weight=0;
    }
    int getWeight()
    {
        return weight;
    }
    void setWeight(int n)
    {
        weight=n;
    }

    ~Object()
    {
        cout<<"析构Object对象"<<endl;
    }
private:
    int weight;
};

class Box:public Object
{
public:
    Box()
    {
        cout<<"析构Box对象"<<endl;
        height=width=0;
    }
    int getHeight()
    {
        return height;
    }
    int getWidth()
    {
        return width;
    }
    void setHeight(int n)
    {
        height=n;
    }
    void setWeight(int n)
    {
        width=n;
    }
    ~Box()
    {
        cout<<"析构Box对象"<<endl;
    }
private:
    int height,width;
};

int main()
{
    Box a;
    return 0;
}
```

程序运行输出:

```
构造Object对象
析构Box对象
析构Box对象
析构Object对象
```



## 7-11 定义一个基类BaseClass，从它派生出类DerivedClass，BaseClass有成员函数fn1()，fn2()，DerivedClass也有成员函数fn1()，fn2()，在主函数中声明一个DerivedClass的对象，分别用DerivedClass的对象以及BaseClass和DerivedClass的指针来调用fn1()，fn2()，观察运行结果。

解:

```c++
#include<iostream>
using namespace std;

class BaseClass
{
public:
    void fn1();
    void fn2();
};

void BaseClass::fn1()
{
    cout<<"调用基类的函数fn1()"<<endl;
}

void BaseClass::fn2()
{
    cout<<"调用基类的函数fn2()"<<endl;
}

class DerivedClass:public BaseClass
{
public:
    void fn1();
    void fn2();
};

void DerivedClass::fn1()
{
    cout<<"调用派生类的函数fn1()"<<endl;
}


void DerivedClass::fn2()
{
    cout<<"调用派生类的函数fn2()"<<endl;
}

int main()
{
    DerivedClass aDerivedClass;
    DerivedClass*pDerivedClass=&aDerivedClass;
    BaseClass *pBaseClass =&aDerivedClass; //派生类对象的地址也可以隐含转换为指向基类的指针

    aDerivedClass.fn1();
    aDerivedClass.fn2();
    pBaseClass->fn1();
    pBaseClass->fn2();
    pDerivedClass->fn1();
    pDerivedClass->fn2();
    return 0;
}
```

程序运行输出:

```c++
调用派生类的函数fn1()
调用派生类的函数fn2()
调用基类的函数fn1()
调用基类的函数fn2()
调用派生类的函数fn1()
调用派生类的函数fn2()
```



## 7-12 组合与继承有什么共同点和差异? 通过组合生成的类与被组合的类之间的逻辑关系是什么? 继承呢?
解:

组合和继承它们都使得已有对象成为新对象的一部分，从而达到代码复用的目的。组合和继承其实反映了两种不同的对象关系。
组合反应的是"有一个(has-a)"的关系，如果类B中存在一个类A的内嵌对象，表示的是每一个B类型的对象都"有一个"A类型的对象，A类型的对象与B类型的对象是部分与整体的关系。

继承反映的是"是一个(is-a)"的关系，如果类A是类B的公有基类，那么这表示每一个B类型的对象都"是一个"A类型的对象，B类型的对象与A类型的对象是特殊与一般的关系。



## 7-13 思考例 7-6 和例 7-8 中Derived类的各个数据成员在Derived对象中存放的位置，编写程序输出它们各自的地址来验证自己的推断。

解:

例 7-6 测试程序:

```c++
#include<iostream>
using namespace std;

class Base1{		//定义基类Base1
public:
    int var;
    void fun(){cout <<"Member of Base1"<<endl;}    
};

class Base2{       //定义基类Base2
public:
    int var;
    void fun(){cout <<"Member of Base2"<<endl;}
};

class Derived:public Base1,public Base2{    //定义派生类Derived
public:
    int var;        //同名数据成员
    void fun(){cout <<"Member of Derived"<<endl;} //同名函数成员
};

int main(){
    Derived d;
    cout<<"Base pointer: "<<&d<<endl;
    cout<<"Base1 's var pointer: "<<&(d.Base1::var)<<endl; //作用域分辨符标识
    cout<<"Base2 's var pointer: "<<&(d.Base2::var)<<endl; 
    return 0;
}
```

运行结果:

```
Base pointer: 0xb55dff8b4                                                                                                                                                          
Base1 's var pointer: 0xb55dff8b4                                                                                                                                                  
Base2 's var pointer: 0xb55dff8b8 
```



例 7-8 测试程序:

```c++
#include<iostream>
using namespace std;

class Base0{        //定义基类Base0
public:
    int var0;
    void fun0(){cout<<"Member of Base0"<<endl;}
};

class Base1:virtual public Base0{    //定义派生类Base1 虚基类
public:
    int var1;
};

class Base2:virtual public Base0{    //定义派生类Base2
public:
    int var2;
};

class Derived:public Base1,public Base2{    //定义派生类Derived
public:
    int var;
    void fun(){cout<<"Member of Derived"<<endl;}
};

int main(){
    Derived d;
    Base0*p=&d;
    p->fun0();
    cout<<"Base pointer: "<<&d<<endl;
    cout<<"Base1 's pointer value: "<<p<<endl;
    cout<<"Base1 's var pointer: "<<&(d.Base1::var1)<<endl;
    cout<<"Base2 's var pointer: "<<&(d.Base2::var2)<<endl;
    cout<<"Derived 's var pointer: "<<&(d.var)<<endl;
    cout<<"Base1 's Base0 's var0 pointer: "<<&(d.Base1::Base0::var0)<<endl; //跟p一样
    cout<<"Base2 's Base0 's var0 pointer: "<<&(d.Base2::Base0::var0)<<endl;
    return 0;
}
```

运行结果:

```txt
Member of Base0
Base pointer: 0x912b5ff6d0
Base1 's pointer value: 0x912b5ff6f0
Base1 's var pointer: 0x912b5ff6d8
Base2 's var pointer: 0x912b5ff6e8
Derived 's var pointer: 0x912b5ff6ec
Base1 's Base0 's var0 pointer: 0x912b5ff6f0
Base2 's Base0 's var0 pointer: 0x912b5ff6f0
```



## 7-14 基类与派生类的对象、指针或引用之间，哪些情况下可以隐含转换？那些情况下可以显式转换？在涉及多重继承或虚继承的情况下，在转换时会面临哪些新问题？

解: 派生类指针可以隐含转换为基类指针，而派生类指针要想转换为基类指针，则转换一定要显式地进行。对于引用来说，情况亦如此。基类对象一般无法被显式转换为派生类对象，而从派生类对象到基类对象的转换能够执行。在多重继承情况下，执行基类指针到派生类指针的显式转换时，有时需要将指针所存储的地址值进行调整后才能得到新指针的值，但是，如果A类型是B类型的虚拟基类。虽然B类型的指针可以隐含转换为A类型指针，但A类型指针却无法通过static_cast隐含转换为B类型的指针。



## 7-15下面的程序能得到预期的结果吗？如何避免类似问题的发生？

```c++
#include<iostream>
using namespace std;
struct Base1{int x;};
struct Base2{float y;};
struct Derived:Base1,Base2{};
int main(){
    Derived*pd=new Derived;
    pd->x=1;pd->y=2.0f;
    void*pv=pd;
    Base2*pb=static_cast<Base2*>(pv);
    cout<<pd->y<<" "<<pb->y<<endl;
    delete pb;
    return 0;
}
```

解: 不能，派生类到基类的转换要直接使用隐式转换。

```c++
#include<iostream>
using namespace std;
struct Base1{int x;};
struct Base2{float y;};
struct Derived:Base1,Base2{};
int main(){
    Derived*pd=new Derived;
    pd->x=1;pd->y=2.0f;
    Base2*pb=pd;
    cout<<pd->y<<" "<<pb->y<<endl;
    delete pd;
    return 0;
}
```

运行结果;

```
2 2
```



 
