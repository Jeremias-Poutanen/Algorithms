#include <iostream>

// a >= b !!
int gcd(int a, int b)
{
	int r = a % b; // 1st remainder

	while (r > 0) // loop until reminder = 0
	{
		a = b;		// a <-- b
		b = r;		// b <-- r
		r = a % b;	// remainder
	}

	return b;
}

int main()
{
	int a = 15341541;
	int b = 5646165;

	std::cout << "gcd(" << a << "," << b << ") = " << gcd(a, b) << std::endl;
}