/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marriche <marriche@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:36:42 by marriche          #+#    #+#             */
/*   Updated: 2026/12/04 17:40:59 by marriche         ###   ########lyon.fr   */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

int ft_printf(const char *, ...);
int	ft_putstr(char *str);
int	ft_putchar(char c);
int	ft_strlen(char *str);
int	ft_putnbr_base(long long nb, char *base);
int	ft_convert(char convert, int len_string, va_list arguments);


#endif
