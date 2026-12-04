/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marriche <marriche@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:36:37 by marriche          #+#    #+#             */
/*   Updated: 2026/12/04 18:09:49 by marriche         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include "ft_printf.h"

int	ft_putnbr_base(long long nb, char *base)
{
	int	base_len;
	int	len_nb;

	len_nb = 0;
	base_len = ft_strlen(base);
	if (nb < 0)
	{
		nb *= -1;
		ft_putchar('-');
		len_nb++;
	}
	if (nb >= base_len)
		len_nb += ft_putnbr_base(nb / base_len, base);
	len_nb++;
	ft_putchar(base[nb % base_len]);
	return (len_nb);
}

int	ft_convert(char convert, int len_string, va_list arguments)
{
	if (convert == 's')
		len_string += ft_putstr(va_arg(arguments, char *));
	else if (convert == 'c')
		len_string += ft_putchar(va_arg(arguments, int));
	else if (convert == 'p')
	{
		if (!va_arg(arguments, unsigned long long))
			return (ft_putstr("(nil)"));
		len_string += ft_putstr("0x");
		len_string += ft_putnbr_base(va_arg(arguments, unsigned long long), "0123456789abcdef");
	}
	else if (convert == 'd' || convert == 'i')
		len_string += ft_putnbr_base((long long)va_arg(arguments, int), "0123456789");
	else if (convert == 'u')
		len_string += ft_putnbr_base(va_arg(arguments, unsigned int), "0123456789");
	else if (convert == 'x')
		len_string += ft_putnbr_base(va_arg(arguments, unsigned int), "0123456789abcdef");
	else if (convert == 'X')
		len_string += ft_putnbr_base(va_arg(arguments, unsigned int), "0123456789ABCDEF");
	else
	{
		len_string += ft_putchar('%');
		len_string += ft_putchar(convert);
	}
	return (len_string);
}

int	ft_printf(const char *str, ...)
{
	va_list	arguments;
	int		len_string;

	len_string = 0;
	va_start(arguments, str);
	while (*str)
	{
		if (*str == '%')
		{
			if (*(str + 1) == '%')
				len_string += ft_putchar('%');
			else if (*(str + 1) == '\0')
				return (-1);
			else
				len_string += ft_convert(*(str + 1), len_string, arguments);
			str += 2;
		}
		else
		{
			len_string += ft_putchar(*str);
			str++;
		}
	}
	va_end(arguments);
	return (len_string);
}

// #include <stdio.h>

// int	main(void)
// {
// 	printf("%d",ft_printf("a%cb", '\0'));
// 	ft_printf("\n\n");
// 	ft_printf("a%cb", '\0');
// }
