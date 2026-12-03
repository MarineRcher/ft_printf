#include <stdarg.h>
#include <stddef.h>
#include "ft_printf.h"


int	ft_putnbr_base(long long nb, int len_nb, char *base)
{
	int	base_len;

	base_len = ft_strlen(base);
	if (nb < 0)
	{
		nb *= -1;
		ft_putchar('-');
		len_nb++;
	}
	if (nb >= base_len)
	{
		len_nb += ft_putnbr_base(nb / base_len, len_nb, base);
		ft_putchar(base[nb % base_len]);
		return (len_nb);
	}
	len_nb++;
	ft_putchar(base[nb % base_len]);
	return (len_nb);
}

void	ft_convert(char	convert, int *len_string, va_list arguments)
{
	if (convert == 's')
		*len_string += ft_putstr(va_arg(arguments, char *));
	else if (convert == 'c')
		*len_string += ft_putchar(va_arg(arguments, int));
	else if (convert == 'p')
	{
		*len_string += ft_putchar('0');
		*len_string += ft_putchar('x');
		*len_string += ft_putnbr_base(va_arg(arguments, long long), 0, "0123456789abcdef");
	}
	else if (convert == 'd' || convert == 'i')
		*len_string += ft_putnbr_base((long long)va_arg(arguments, int), 0, "0123456789");
	else if (convert == 'u')
		*len_string += ft_putnbr_base(va_arg(arguments, unsigned long long), 0, "0123456789");
	else if (convert == 'x')
		*len_string += ft_putnbr_base(va_arg(arguments, unsigned long long), 0, "0123456789abcdef");
	else if (convert == 'X')
		*len_string += ft_putnbr_base(va_arg(arguments, unsigned long long), 0, "0123456789ABCDEF");
}

int	ft_printf(const char *str,...)
{
	va_list	arguments;
	size_t	i;
	int		len_string;

	i = 0;
	len_string = 0;
	va_start(arguments, str);
	while (str[i])
	{
		if (str[i] == '%')
		{
			if (str[i + 1] == '%')
				len_string += ft_putchar('%');
			else
				ft_convert(str[i + 1], &len_string, arguments);
			i += 2;
		}
		else
		{
			len_string += ft_putchar(str[i]);
			i++;
		}
	}
	va_end(arguments);
	return (len_string);
}

// test avec null, int_min, int_max
// len_string marche pas
#include <stdio.h>

int	main(void)
{
	int	nb;

	ft_printf("%d\n", nb);

	printf("%d", nb);
}
