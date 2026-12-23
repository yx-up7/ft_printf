/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 17:45:34 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/14 10:36:09 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	numder_bytes(int num)
{
	int	count;

	count = 0;
	while (num > 0)
	{
		num = num / 10;
		count++;
	}
	return (count);
}

static void	print_nub(int nb, int fd)
{
	char	numder;

	if (nb > 0)
	{
		print_nub(nb / 10, fd);
		numder = nb % 10 + '0';
		write(fd, &numder, 1);
	}
}

int	ft_putnbr_fd(int n, int fd)
{
	int	count;

	count = 0;
	if (n == 0)
	{
		write(fd, "0", 1);
		count = 1;
	}
	else if (n == -2147483648)
	{
		write(fd, "-2147483648", 11);
		count = 11;
	}
	else
	{
		if (n < 0)
		{
			n = -n;
			write(fd, "-", 1);
			count++;
		}
		print_nub(n, fd);
		count += numder_bytes(n);
	}
	return (count);
}
