#include "main.h"

int check_prime(int n, int i);

/**
 * check_prime - checks if n has a divisor starting from i
 * @n: number to check
 * @i: current divisor candidate
 *
 * Return: 1 if no divisor found, 0 otherwise
 */
int check_prime(int n, int i)
{
	if (i > n / i)
		return (1);
	if (n % i == 0)
		return (0);
	return (check_prime(n, i + 1));
}

/**
 * is_prime_number - checks if a number is prime
 * @n: number to check
 *
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);
	return (check_prime(n, 2));
}
