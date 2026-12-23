/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_char.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 15:34:03 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/14 15:47:07 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_char(va_list arg)
{
	char	chracter;

	chracter = (char)va_arg(arg, int);
	ft_putchar_fd(chracter, 1);
	return (1);
}
