/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ShrubberyCreationForm.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ggabor <ggabor@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 14:49:37 by ggabor            #+#    #+#             */
/*   Updated: 2026/11/22 14:49:38 by ggabor           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <iostream>

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("ShrubberyCreationForm", 145, 137), _target("default")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other)
	: AForm(other), _target(other._target)
{
}

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		this->_target = other._target;
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

const std::string& ShrubberyCreationForm::getTarget() const
{
	return this->_target;
}

void ShrubberyCreationForm::executeAction() const
{
	std::string		filename = this->_target + "_shrubbery";
	std::ofstream	outfile(filename.c_str());

	if (!outfile.is_open())
	{
		std::cout << "Error: could not create file " << filename << std::endl;
		return ;
	}
	outfile << "       _-_              _-_" << std::endl;
	outfile << "    /~~   ~~\\        /~~   ~~\\" << std::endl;
	outfile << " /~~         ~~\\  /~~         ~~\\" << std::endl;
	outfile << "{               }{               }" << std::endl;
	outfile << " \\  _-     -_  /  \\  _-     -_  /" << std::endl;
	outfile << "   ~  \\\\ //  ~      ~  \\\\ //  ~" << std::endl;
	outfile << "_- -   | | _- _  _- -   | | _- _" << std::endl;
	outfile << "  _ -  | |   -_    _ -  | |   -_" << std::endl;
	outfile << "      // \\\\            // \\\\" << std::endl;
	outfile.close();
}
