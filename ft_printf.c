/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tommilli <tommilli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 16:19:55 by tommilli          #+#    #+#             */
/*   Updated: 2026/12/01 15:48:37 by tommilli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_input(char c, va_list *args)
{
	if (c == 'x')
		return (ft_puthex(va_arg(*args, unsigned int), "0123456789abcdef"));
	else if (c == 'X')
		return (ft_puthex(va_arg(*args, unsigned int), "0123456789ABCDEF"));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	else if (c == 'u')
		return (ft_putnbr(va_arg(*args, unsigned int)));
	else if (c == 'c')
		return (ft_putchar(va_arg(*args, int)));
	else if (c == 's')
		return (ft_putstr(va_arg(*args, char *)));
	else if (c == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	else if (c == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *input, ...)
{
	va_list	args;
	int		count;

	count = 0;
	if (!input)
		return (-1);
	va_start(args, input);
	while (*input)
	{
		if (*input == '%' && *(input + 1))
		{
			input++;
			count += ft_input(*input, &args);
		}
		else
			count += ft_putchar(*input);
		input++;
	}
	va_end(args);
	return (count);
}

int	ft_putptr(void *ptr)
{
	if (!ptr)
		return (write(1, "(nil)", 5));
	write(1, "0x", 2);
	return (2 + ft_puthex((unsigned long)ptr, "0123456789abcdef"));
}

// #include <stdio.h>

// int	main(void)
// {
// 	int	mine;
// 	int	real;
// 	int x = 42;

// 	mine = ft_printf("%c\n", 'A');
// 	real = printf("%c\n", 'A');
// 	printf("mine = %d | real = %d\n", mine, real);

// 	mine = ft_printf("%s\n", "salut");
// 	real = printf("%s\n", "salut");
// 	printf("mine = %d | real = %d\n", mine, real);
// 	mine = ft_printf("%s\n", "");
// 	real = printf("%s\n", "");
// 	printf("mine = %d | real = %d\n", mine, real);

// 	mine = ft_printf("%p\n", &x);
// 	real = printf("%p\n", &x);
// 	printf("mine = %d | real = %d\n", mine, real);

// 	mine = ft_printf("%d\n", x);
// 	real = printf("%d\n", x);
// 	printf("mine = %d | real = %d\n", mine, real);
// }