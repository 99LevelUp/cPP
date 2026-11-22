/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ggabor <ggabor@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:46:47 by ggabor            #+#    #+#             */
/*   Updated: 2026/11/22 14:46:48 by ggabor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int main()
{
	Bureaucrat boss("Zaphod", 1);
	Bureaucrat mid("Arthur", 50);
	Bureaucrat low("Marvin", 140);

	ShrubberyCreationForm	shrub("home");
	RobotomyRequestForm		robo("Bender");
	PresidentialPardonForm	pardon("Ford Prefect");

	std::cout << "=== Test 1: Execute unsigned forms ===" << std::endl;
	boss.executeForm(shrub);
	boss.executeForm(robo);
	boss.executeForm(pardon);

	std::cout << "\n=== Test 2: ShrubberyCreationForm (sign 145, exec 137) ===" << std::endl;
	low.signForm(shrub);
	low.executeForm(shrub);
	mid.executeForm(shrub);

	std::cout << "\n=== Test 3: RobotomyRequestForm (sign 72, exec 45) ===" << std::endl;
	low.signForm(robo);
	mid.signForm(robo);
	mid.executeForm(robo);
	boss.executeForm(robo);
	boss.executeForm(robo);
	boss.executeForm(robo);
	boss.executeForm(robo);

	std::cout << "\n=== Test 4: PresidentialPardonForm (sign 25, exec 5) ===" << std::endl;
	mid.signForm(pardon);
	boss.signForm(pardon);
	mid.executeForm(pardon);
	boss.executeForm(pardon);

	std::cout << "\n=== Test 5: Polymorphism via AForm pointer ===" << std::endl;
	AForm* polyForm = new PresidentialPardonForm("Trillian");
	std::cout << *polyForm << std::endl;
	boss.signForm(*polyForm);
	boss.executeForm(*polyForm);
	delete polyForm;

	return 0;
}
