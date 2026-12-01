/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adesmet <adesmet@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 14:55:58 by adesmet           #+#    #+#             */
/*   Updated: 2026/11/19 13:06:28 by adesmet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft/libft.h"

int	ft_parse(const char *toParse, va_list args)
{
	char	specifier;

	specifier = *toParse;
	if (specifier == 'c' || specifier == '%')
		return (ft_print_cp(specifier, args));
	if (specifier == 's')
		return (ft_print_s(args));
	if (specifier == 'p' || specifier == 'x' || specifier == 'X')
		return (ft_print_px(specifier, args));
	if (specifier == 'd' || specifier == 'i')
		return (ft_print_di(args));
	if (specifier == 'u')
		return (ft_print_u(args));
	return (0);
}

int	ft_printf(const char *toParse, ...)
{
	va_list	args;
	int		ans;

	if (!toParse)
		return (-1);
	ans = 0;
	va_start(args, toParse);
	while (*toParse)
	{
		if (*toParse == '%' && toParse[1] == '\0')
			return (va_end(args), -1);
		if (*toParse == '%')
		{
			toParse++;
			ans += ft_parse(toParse, args);
		}
		else
		{
			write(1, toParse, 1);
			ans++;
		}
		toParse++;
	}
	return (va_end(args), ans);
}
