#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

int main()
{
	int a = 10;
	int b = 3;

	cout << a/b << '\n';
	cout << (float)a/b << '\n';
	cout << (float)(a/b) << '\n';
	cout << 1.0 * a/b << '\n';
	cout << 1.0 * (a/b) << '\n';
	cout << static_cast<float>(a)/b << '\n';

	return 0;
}
