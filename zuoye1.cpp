#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main()
{
	string name;
	int age;
	double high;

	cout << "请输入姓名：\n";
	getline(cin,name);
	cout <<"请输入年龄：\n";
	cin >> age;
	cout <<"请输入身高（m):\n";
	cin >> high;

	cout << "我的姓名是：" << name << '\n'<< "我的年龄是：" << age << '\n'<<"我的身高是：" << fixed << setprecision(2) << high << '\n';

	return 0;
}
