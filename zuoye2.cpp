#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main()
{
//	ios::sync_with_stdio(false);
//	cin.tie(nullptr);

	signed int a,b;

	cout << "请输入2个整数：\na:";
	cin >> a;
	cout << "b:";
	cin >> b;

	cout <<"a+b=" << a + b << "\na-b=" << a - b << "\na*b=" << a * b << "\na/b=" << (int)a / b << '\n';

	return 0;
}
