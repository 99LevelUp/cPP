/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ggabor <ggabor@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:46:27 by ggabor            #+#    #+#             */
/*   Updated: 2026/11/22 14:46:28 by ggabor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Bureaucrat.hpp"
#include "Form.hpp"

int main()
{
	std::cout << "=== Test 1: Form creation & invalid grades ===" << std::endl;
	try
	{
		Form invalidHigh("TopSecret", 0, 50);
		std::cout << invalidHigh << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception (sign 0): " << e.what() << std::endl;
	}

	try
	{
		Form invalidLow("TrashForm", 50, 151);
		std::cout << invalidLow << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Caught exception (exec 151): " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 2: Signing forms (fail & success) ===" << std::endl;
	try
	{
		Bureaucrat junior("Junior", 50);
		Bureaucrat senior("Senior", 10);
		Form taxForm("Tax Return 28A", 20, 10);

		std::cout << junior << std::endl;
		std::cout << senior << std::endl;
		std::cout << taxForm << std::endl;

		junior.signForm(taxForm);
		std::cout << taxForm << std::endl;

		senior.signForm(taxForm);
		std::cout << taxForm << std::endl;

		std::cout << "\n=== Test 3: Copy & Assignment of Form ===" << std::endl;
		Form copied(taxForm);
		Form assigned;
		assigned = taxForm;
		std::cout << "Copied:   " << copied << std::endl;
		std::cout << "Assigned: " << assigned << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Unexpected exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 4: Boundary grade (exact match) ===" << std::endl;
	try
	{
		Bureaucrat exact("ExactClerk", 42);
		Form exactForm("Exact42", 42, 42);
		exact.signForm(exactForm);
		std::cout << exactForm << std::endl;
	}
	catch (std::exception& e)
	{
		std::cout << "Unexpected exception: " << e.what() << std::endl;
	}

	return 0;
}
