/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ggabor <ggabor@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:46:04 by ggabor            #+#    #+#             */
/*   Updated: 2026/11/22 14:46:05 by ggabor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Bureaucrat.hpp"

int main()
{
	std::cout << "=== Test 1: Valid Bureaucrat & Orthodox Canonical Form ===" << std::endl;
	try
	{
		Bureaucrat def;
		Bureaucrat alice("Alice", 3);
		Bureaucrat copy(alice);
		Bureaucrat assigned("Bob", 100);
		assigned = alice;

		std::cout << def << std::endl;
		std::cout << alice << std::endl;
		std::cout << copy << std::endl;
		std::cout << assigned << std::endl;

		std::cout << "Incrementing Alice (3 -> 2):" << std::endl;
		alice.incrementGrade();
		std::cout << alice << std::endl;

		std::cout << "Decrementing Alice (2 -> 3):" << std::endl;
		alice.decrementGrade();
		std::cout << alice << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Unexpected exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 2: Constructor grade too high (0) ===" << std::endl;
	try
	{
		Bureaucrat tooHigh("Boss", 0);
		std::cout << tooHigh << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 3: Constructor grade too low (151) ===" << std::endl;
	try
	{
		Bureaucrat tooLow("Intern", 151);
		std::cout << tooLow << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 4: Increment beyond grade 1 ===" << std::endl;
	try
	{
		Bureaucrat top("President", 1);
		std::cout << top << std::endl;
		top.incrementGrade();
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 5: Decrement beyond grade 150 ===" << std::endl;
	try
	{
		Bureaucrat bottom("Clerk", 150);
		std::cout << bottom << std::endl;
		bottom.decrementGrade();
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception: " << e.what() << std::endl;
	}

	return 0;
}
