/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 09:54:12 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/19 10:00:16 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_conversions(va_list arg, const char *format, size_t index)
{
	size_t	count;

	count = 0;
	if (format[index] == 'd' || format[index] == 'i')
		count += ft_print_int(arg);
	else if (format[index] == 'c')
		count += ft_print_char(arg);
	else if (format[index] == 's')
		count += ft_print_str(arg);
	else if (format[index] == 'p')
		count += ft_print_ptr(arg);
	else if (format[index] == 'u')
		count += ft_print_un(arg);
	else if (format[index] == 'x' || format[index] == 'X')
		count += ft_print_hex(arg, format[index]);
	else if (format[index] == '%')
		count += write(1, &format[index], 1);
	else
	{
		count += write(1, "%", 1);
		count += write(1, &format[index], 1);
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	arg;
	size_t	index;
	size_t	count;

	count = 0;
	if (!format)
		return (-1);
	va_start(arg, format);
	index = 0;
	while (format[index] != '\0')
	{
		if (format[index] == '%')
		{
			index++;
			if (format[index] == '\0')
				break ;
			count += ft_conversions(arg, format, index);
		}
		else
			count += write(1, &format[index], 1);
		index++;
	}
	va_end(arg);
	return (count);
}
