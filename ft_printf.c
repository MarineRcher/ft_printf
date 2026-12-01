#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	ft_putstr(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		ft_putchar(str[i]);
		i++;
	}
	return (i);
}

int	ft_putnbr(int nb)
{
	int	len_nb;

	len_nb = 0;
	while (nb <= 9)
	{

	}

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
			if (str[i + 1] == 's')
			{
				len_string += ft_putstr(va_arg(arguments, char *));
				i += 2;
			}
			else if (str[i + 1] == 'c')
			{
				ft_putchar(va_arg(arguments, int));
				len_string++;
				i += 2;
			}
			// else if (c == 'p')
			// else if (c == 'd')
			// else if (c == 'i')
			// else if (c == 'u')
			// else if (c == 'x')
			// else if (c == 'X')
			else
			{
				ft_putchar(str[i]);
				len_string++;
				i += 2;
			}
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

int	main(void)
{
	// char	str = 'c';
	printf("%d", ft_printf("%%"));
}
