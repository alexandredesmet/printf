/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_fn.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adesmet <adesmet@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 16:28:22 by adesmet           #+#    #+#             */
/*   Updated: 2026/11/19 12:48:06 by adesmet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft/libft.h"

int	ft_print_cp(char specifier, va_list args)
{
	char	to_print;

	if (specifier == '%')
	{
		write(1, "%", 1);
		return (1);
	}
	to_print = (char)va_arg(args, int);
	write(1, &to_print, 1);
	return (1);
}

int	ft_print_s(va_list args)
{
	char	*to_print;
	int		slen;

	to_print = va_arg(args, char *);
	if (!to_print)
		to_print = "(null)";
	slen = ft_strlen(to_print);
	write(1, to_print, slen);
	return (slen);
}

int	ft_print_di(va_list args)
{
	char	*to_print;
	int		slen;

	to_print = ft_itoa(va_arg(args, int));
	slen = ft_strlen(to_print);
	write(1, to_print, slen);
	free(to_print);
	return (slen);
}

int	ft_print_u(va_list args)
{
	char	*to_print;
	int		slen;

	to_print = ft_utoa_base(va_arg(args, unsigned int), "0123456789");
	slen = ft_strlen(to_print);
	write(1, to_print, slen);
	free(to_print);
	return (slen);
}

int	ft_print_px(char specifier, va_list args)
{
	char	*to_print;
	char	*tmp;
	char	*ptr;
	int		slen;

	if (specifier == 'x')
		to_print = ft_utoa_base(va_arg(args, unsigned int), "0123456789abcdef");
	if (specifier == 'X')
		to_print = ft_utoa_base(va_arg(args, unsigned int), "0123456789ABCDEF");
	if (specifier == 'p')
	{
		ptr = va_arg(args, void *);
		if (!ptr)
			to_print = ft_strdup("(nil)");
		else
		{
			tmp = ft_utoa_base((unsigned long long)ptr, "0123456789abcdef");
			to_print = ft_strjoin("0x", tmp);
			free(tmp);
		}
	}
	slen = ft_strlen(to_print);
	write(1, to_print, slen);
	free(to_print);
	return (slen);
}
