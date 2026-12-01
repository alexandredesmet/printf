/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adesmet <adesmet@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 19:23:02 by adesmet           #+#    #+#             */
/*   Updated: 2026/11/19 12:48:05 by adesmet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft/libft.h"

int	ft_count_digit(unsigned long long n, unsigned long long base)
{
	int	i;

	i = 1;
	while (n >= base)
	{
		n /= base;
		i++;
	}
	return (i);
}

char	*ft_utoa_base(unsigned long long n, char *base)
{
	char				*ans;
	int					size;
	unsigned long long	radix;

	radix = ft_strlen(base);
	size = ft_count_digit(n, radix);
	ans = malloc((sizeof(char)) * (size + 1));
	if (!ans)
		return (NULL);
	ans[size] = '\0';
	size--;
	while (n >= radix)
	{
		ans[size--] = base[n % radix];
		n /= radix;
	}
	ans[size] = base[n % radix];
	return (ans);
}
