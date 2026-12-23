/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 09:54:21 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/19 09:54:22 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stddef.h>
# include <unistd.h>
# include "libft/libft.h"
# include <stdarg.h>
# include <stdint.h>

int	ft_print_int(va_list arg);
int	ft_printf(const char *format, ...);
int	ft_print_char(va_list arg);
int	ft_print_str(va_list arg);
int	ft_print_hex(va_list arg, char version);
int	ft_print_ptr(va_list arg);
int	ft_print_un(va_list arg);
int	print_hex_ptr(uintptr_t addreas, char *base);

#endif
