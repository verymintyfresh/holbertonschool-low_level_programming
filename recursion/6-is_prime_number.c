#include "main.h"

/**
 * is_prime_number - Checks if a given number is prime
 * @n: an integer
 * Return: 1 if prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);
	
	return (prime_helper(n, 2));
}

/**
 * prime_helper - Checks if a given number is prime in an extremely naive way
 * @n: an integer
 * @sieve: an integer
 * Return: 1 if prime, 0 otherwise
 */
int prime_helper(int n, int sieve)
{
	if (sieve >= n / 2)
		return (1);

	if (n % sieve == 0)
		return (0);
	else
		return (prime_helper(n, sieve + 1));
}
