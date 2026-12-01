/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adesmet <adesmet@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 14:56:06 by adesmet           #+#    #+#             */
/*   Updated: 2026/11/19 12:57:37 by adesmet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_printf(const char *toParse, ...);

int		ft_print_cp(char specifier, va_list args);
int		ft_print_s(va_list args);
int		ft_print_px(char specifier, va_list args);
int		ft_print_di(va_list args);
int		ft_print_u(va_list args);

int		ft_count_digit(unsigned long long n, unsigned long long base);
char	*ft_utoa_base(unsigned long long n, char *base);

#endif