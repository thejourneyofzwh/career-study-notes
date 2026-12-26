## 变量类型
cpp和c有相似的变量类型

| 数据类型           |         | 字节       |     |
| -------------- | ------- | -------- | --- |
| int（u/s)       | 整形      | 4        |     |
| short(u/s)     | 短整形     | 2        |     |
| long(u/s)      | 长整形     | 8（有的是4）  |     |
| long long(u/s) | 更长      | 8        |     |
| float          | 单精度浮点数  | 4        |     |
| double         | 双精度浮点数  | 8        |     |
| long double    | 扩展精度浮点数 | 16（8或12） |     |
| void           | 无类型     |          |     |
| bool           | 布尔值     | 1        |     |
| char           | 字符型     | 1        |     |

## 头文件
cpp和c的头文件及其相似，大多数为去掉.h然后加c

| C           | Cpp               | 说明       |
| ----------- | ----------------- | -------- |
| <stdio.h>   | `<iostream>`      | 标准输入输出   |
| <string.h>  | `<cstring>`       | 字符串操作函数  |
| <stdlib.h>  | `<cstdlib>`       | 通用实用函数   |
| <math.h>    | `<cmath>`         | 数学函数     |
| <ctype.h>   | `<cctype>`        | 字符处理函数   |
| <time.h>    | `<ctime>`         | 时间函数     |
| <assert.h>  | `<cassert>`       | 断言宏      |
| <errno.h>   | `<cerrno>`        | 错误玛      |
| <limits.h>  | `<climits>`       | 基本数据类型限制 |
| <float.h>   | `<cfloat>`        | 浮点数据类型限制 |
| <stddef.h>  | `<cstddef>`       | 标准定义     |
| <stdint.h>  | `<cstdin>`        | 固定宽度整数类型 |
| <stdbool.h> | `<cstdbool>`或直接使用 | 布尔类型     |

一些值得关注的异同：
1.cpp自带bool类型，而c需要<stdbool.h>
2.cpp有cpp标准库`<string>`提供的字符串类string，比如：

```
#include <string>
std::string s = "hello";
s += "world";            // 字符串拼接！！！！

```
而c使用字符数组：
```
char name[] = "hello world"
```
`<string>`：是cpp标准库，定义了std：：string
`<cstring>`：是c头文件<string.h>的cpp版本，里面都是操作字符串的函数

### 多出来的一些重要概念
1引用
2类（后续学到补充）
## 命名空间

头文件声明后面加上：
`using namespace std;`
Cpp为了避免不同库之间的命名冲突，把所有标准库的内容（cin，cout，vector，sort，string等）都放在了std这个专属命名空间里，如果不加这句话，每次用标准库的东西必须加std：：，比如std::cout。
这句话的意思是告诉编译器：把std命名空间里的所有名字，都引入到当前的全局作用域。这样就能直接写cout。


## 输入输出


| 对比项目   | C语言      | C++                  |
| ------ | -------- | -------------------- |
| 头文件    | stdio.h  | iostream             |
| 输入     | scanf()  | cin                  |
| 输出     | printf() | cout                 |
| 输入格式   | 需要格式说明符  | 根据变量类型自动处理           |
| 输出格式   | 需要格式说明符  | 根据变量类型自动处理           |
| 换行     | \n       | \n或endl              |
| 输入变量地址 | 需要&      | 不需要                  |
| 字符串    | char数组   | string               |
| 格式控制   | %d、%f等   | fixied、setprecision等 |

> 注意：在C++中依然可以使用printf和scanf

C语言中的格式控制符：

| 格式控制符 | 对应类型              | 含义     |
| ----- | ----------------- | ------ |
| %d    | int               | 十进制整数  |
| %f    | float（double输出也用） | 浮点数    |
| %c    | char              | 单个字符   |
| %s    | 字符数组              | 字符串    |
| %ld   | long              | 长整数    |
| %lld  | long long         | 更长整数   |
| %lf   | double（scanf输入时）  | 双精度浮点数 |
| %u    | unsigned int      | 无符号整数  |
| %x    | 整数                | 十六进制输出 |
scsanf要注意：
1.空格 回车 都算作字符，比如说：

```
scanf("%c%c",&i,&j);
```

此时输入时应该直接输入两个 字符，中间不要空格或者回车，不然回车或空格会被当作字符输入

2.原样输入，scanf中字符串里有什么，输入时也要原样输入，否则会出现错误，比如：

```
scanf("请输入%c",&i);
```
在输入时应该输入“请输入(字符)“，不然会报错
scanf会跳过空白（空格回车tab），但是普通字符串要求匹配
![[c-scanf.c]]


### cin和cout
#### cin

```
int a;
cin >> a;
```
`>>`叫做输入流提取运算符
cin不需要格式说明符，也不需要取地址符&

当cin遇到空格，比如：

```
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string name;

    cin >> name;

    cout << name << endl;

    return 0;
}
```

![[cin.cpp]]
如果输入：zhu wei hua
输出的结果是：zhu

因为cin遇到空格、制表符、回车就会停止读取
如何解决？
getline函数，属于`<string>`,可以用来读取一整行的字符串，包括空格:
```
#include <iostream>
#include <string>
using namespace std;

int main()
{
    string name;

    getline(cin, name);

    cout << name << endl;

    return 0;
}
```

![[getline.cpp]]

这里有一个后续需要注意的问题：

如果前面先使用 `cin >>` 输入数字，再使用 `getline()`，可能会读到前一次输入遗留的换行符。

例如：

```
int age;
string name;

cin >> age;
getline(cin, name);
```

这时 `getline` 可能直接读取到一个空字符串。

通常这样解决：

```
cin >> age;
cin.ignore();
getline(cin, name);
```


#### cout

```
cout << "name is " << name << endl;
```

`<<` 叫输出流插入运算符

cout不需要格式说明符，且可以连续输出不同类型的数据：

```
int age = 23;
double height = 1.75;
string name = "Zhang";

cout << name << "今年" << age
     << "岁，身高" << height << "米" << endl;
```

不需要考虑 `%d`、`%f`、`%s` 分别对应什么。

cout 如何控制输出格式？？

两个东西：

- `fixed`：使用定点小数形式输出。
- `setprecision(2)`：配合 `fixed`，表示保留小数点后两位。

注意，如果不使用 `fixed`，`setprecision(2)` 表示的是总有效数字位数，而不是小数位数。

这个两个函数都属于`<iomanip>` ,能让cout精准输出多少位的整数或者小数
![[cout.cpp]]

对比：
C：
```
double price = 12.34567;

printf("%.2f\n", price);
```
C++：
```
double price = 12.34567;

cout << fixed << setprecision(2) << price << endl;
```

#### endl 和 \n

C++ 经常这样写：

```
cout << "Hello" << endl;
```

但其实也可以写：

```
cout << "Hello\n";
```

它们都能换行。

区别是：

- `endl`：换行，并刷新输出缓冲区。
- `\n`：只换行，通常不会主动刷新缓冲区。

对于大量输出的算法题，通常推荐：

```
cout << result << '\n';
```

避免频繁刷新缓冲区。

#### 使用cpp做算法时额外需要的两行代码：

`ios::sync_with_stdio(false);`
关闭cin和c语言stdio的同步，默认开启会拖慢速度，关闭后读写的效率会大幅提升

`cin.tie(nullptr)`;
解开cin和cout的绑定，默认cin会刷新cout，解绑后省去多余操作，减少耗时

快速输入输出设置：

```
#include <iostream>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 你的代码

    return 0;
}
```
**使用这两条语句后，不要再混用 `scanf/printf` 和 `cin/cout`，以免出现输入输出顺序方面的问题。**

因为缓冲区的存在，第二句`cin.tie(nullptr);`会导致cout和cin不能按照顺序显示，所以：
##### 方法一：使用 flush（推荐）

```
cout << "请输入数字：" << flush;
cin >> a;
```

`flush` 的作用就是立即刷新输出缓冲区。

##### 方法二：使用 endl

```
cout << "请输入数字：" << endl;
cin >> a;
```

`endl` 既换行，也会刷新缓冲区。

但不要为了刷新缓冲区而在所有输出语句后面都写 `endl`。

## 总结：基本输入输出


| C                             | C++                  | 说明       |
| ----------------------------- | -------------------- | -------- |
| `scanf("%d,&x");`             | `cin >> x;`          | 读取整数     |
| `scanf("%d %d",&x,&y);`       | `cin >> x >> y;`     | 读取多个整数   |
| `scanf("%s",s);` 这里的s为数组名即首地址 | `cin >> s;`          | 读取字符串    |
| `printf("%d",x);`             | `cout << x;`         | 输出整数     |
| `printf("%d\n",x);`           | `cout << x << endl;` | 输出整数并换行  |
| `printf("%s",s);`             | `cout << s;`         | 输出字符串    |
| `puts(s)`                     | `cout << s << endl;` | 输出字符串并换行 |
| `gets(s)`                     | `getline(cin , s);`  | 读取一整行字符串 |
| `i = getchar()；`              |                      | 读取单个字符   |
| `putchar(s);`                 |                      | 输出单个字符   |
注意：静态数组容易越界！！！

```
char s[10];
scanf("%s",s);      //这里最多读9个字符，预留位置给‘\0’数组结束符
```
对应C++，如果s是string类则无妨，但若s是静态数组，则需要注意同样的问题。


## 作业
### 练习 1：个人信息输出

编写一个 C++ 程序，要求用户输入：

- 姓名
- 年龄
- 身高

然后输出：

```
我的姓名是：Zhang Wei
我的年龄是：23
我的身高是：1.75
```

要求：

- 姓名允许包含空格。
- 年龄使用 `int`。
- 身高使用 `double`。
- 身高保留两位小数。
![[zuoye1.cpp]]
### 练习 2：两数计算

输入两个整数 `a`、`b`。

输出：

```
a + b =
a - b =
a * b =
a / b =
```

要求使用 `cin` 和 `cout`。

注意：除法需要考虑整数除法的问题。

例如：

```
输入：10 3
```

如果直接使用两个整数相除，结果是多少？如果想得到小数结果，应该怎么修改？
![[zuoye2.cpp]]
### 练习 3：思考题

回答下面几个问题：

1. C 语言的 `scanf("%d", &a)` 为什么需要 `&`，而 C++ 的 `cin >> a` 不需要？
2. `cin >> str` 和 `getline(cin, str)` 有什么区别？
3. `float` 和 `double` 在使用 `printf` 输出时，应该分别使用什么格式说明符？
4. `endl` 和 `'\n'` 有什么区别？

![[zuoye3.txt]]