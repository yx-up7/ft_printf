/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_str.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 09:54:02 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/19 09:54:03 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_str(va_list arg)
{
	char	*string;

	string = va_arg(arg, char *);
	if (!string)
		string = "(null)";
	ft_putstr_fd(string, 1);
	return (ft_strlen(string));
}
