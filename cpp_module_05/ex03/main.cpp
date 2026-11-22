/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ggabor <ggabor@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:49:19 by ggabor            #+#    #+#             */
/*   Updated: 2026/11/22 14:49:20 by ggabor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"

int main()
{
	Intern		someRandomIntern;
	Bureaucrat	boss("Boss", 1);
	AForm*		form;

	std::cout << "=== Test 1: Robotomy Request (subject example) ===" << std::endl;
	form = someRandomIntern.makeForm("robotomy request", "Bender");
	if (form != NULL)
	{
		std::cout << *form << std::endl;
		boss.signForm(*form);
		boss.executeForm(*form);
		delete form;
	}

	std::cout << "\n=== Test 2: Shrubbery Creation ===" << std::endl;
	form = someRandomIntern.makeForm("shrubbery creation", "garden");
	if (form != NULL)
	{
		std::cout << *form << std::endl;
		boss.signForm(*form);
		boss.executeForm(*form);
		delete form;
	}

	std::cout << "\n=== Test 3: Presidential Pardon ===" << std::endl;
	form = someRandomIntern.makeForm("presidential pardon", "Arthur Dent");
	if (form != NULL)
	{
		std::cout << *form << std::endl;
		boss.signForm(*form);
		boss.executeForm(*form);
		delete form;
	}

	std::cout << "\n=== Test 4: Unknown Form ===" << std::endl;
	form = someRandomIntern.makeForm("coffee making", "Office");
	if (form == NULL)
		std::cout << "Returned NULL safely (no memory leak)." << std::endl;

	return 0;
}
