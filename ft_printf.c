#include <stdarg.h>
#include <stddef.h>
#include "ft_printf.h"


int	ft_putnbr_base(int nb, int len_nb, char *base)
{
	int	base_len;

	base_len = ft_strlen(base);
	if (nb < 0)
	{
		nb *= -1;
		ft_putchar('-');
		len_nb++;
	}
	if (nb > 9)
	{
		len_nb++;
		ft_putnbr_base(nb / base_len, len_nb, base);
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
	{
		ft_putchar(va_arg(arguments, int));
		(*len_string)++;
	}
	else if (convert == 'p')
		*len_string += ft_putnbr_base(va_arg(arguments, int), 0, "0123456789ABCDEF");
	else if (convert == 'd')
		*len_string += ft_putnbr_base(va_arg(arguments, int), 0, "0123456789");
	else if (convert == 'i')
		*len_string += ft_putnbr_base(va_arg(arguments, int), 0, "0123456789");
	else if (convert == 'u')
		*len_string += ft_putnbr_base(va_arg(arguments, int), 0, "0123456789");
	else if (convert == 'x')
		*len_string += ft_putnbr_base(va_arg(arguments, int), 0, "0123456789abcdef");
	else if (convert == 'X')
		*len_string += ft_putnbr_base(va_arg(arguments, int), 0, "0123456789ABCDEF");
}

int	ft_printf(const char *str,...)
{
	va_list	arguments;
	size_t	i;
	int	len_string;

	i = 0;
	len_string = 0;
	va_start(arguments, str);
	while (str[i])
	{
		if (str[i] == '%')
		{
			if (str[i + 1] == '%')
				ft_putchar('%');
			else
				ft_convert(str[i + 1], &len_string, arguments);
			i += 2;
		}
		else
		{
			ft_putchar(str[i]);
			len_string++;
			i++;
		}
	}
	va_end(arguments);
	return (len_string);
}

#include <stdio.h>

int	main(void)
{
	int	nb = 42;
	void	*c =&nb;

	ft_printf("%X\n", nb);

	printf("%p", c);
}
